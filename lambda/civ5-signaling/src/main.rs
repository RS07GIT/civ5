//! Civ5TurboNet Pure-Rust ARM64 AWS Lambda WebSocket Signaling & Fallback Relay.
//!
//! 100% wire-compatible with `kw-lan-installer`'s AWS API Gateway WebSocket Lambda:
//!   - Routes `$connect`, `$disconnect`, and `$default`
//!   - Persists room memberships in DynamoDB (with 2-hour TTL auto-cleanup)
//!   - Assigns unique virtual LAN IPs in `10.250.0.10..10.250.254.254`
//!   - Relays `signal` (STUN/LAN UDP candidates for direct P2P hole punching)
//!   - Relays `udp` (`to_ip: Some(ip)` unicast or `to_ip: None` room broadcast) for strict NATs
//!   - Echoes `ping` -> `pong` for RTT & keepalive

use aws_sdk_apigatewaymanagement::primitives::Blob;
use aws_sdk_apigatewaymanagement::Client as ApiGwClient;
use aws_sdk_dynamodb::types::AttributeValue;
use aws_sdk_dynamodb::Client as DdbClient;
use lambda_runtime::{service_fn, Error, LambdaEvent};
use serde::{Deserialize, Serialize};
use serde_json::{json, Value};
use std::collections::HashSet;
use std::net::{Ipv4Addr, SocketAddrV4};
use std::time::{SystemTime, UNIX_EPOCH};

const TTL_SECS: u64 = 7200;

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
enum CandidateKind {
    Host,
    ServerReflexive,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
struct CandidateEndpoint {
    addr: SocketAddrV4,
    kind: CandidateKind,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
struct PeerSummary {
    peer_id: String,
    virtual_ip: Ipv4Addr,
    name: String,
}

#[derive(Debug, Clone, Deserialize)]
#[serde(tag = "type", rename_all = "snake_case")]
enum ClientMsg {
    Hello {
        room: String,
        name: String,
        #[serde(default)]
        secret: Option<String>,
    },
    Signal {
        to: String,
        candidates: Vec<CandidateEndpoint>,
        punch_token: u64,
    },
    Udp {
        to_ip: Option<Ipv4Addr>,
        src_port: u16,
        dst_port: u16,
        payload_b64: String,
    },
    Ping {
        seq: u64,
        sent_ms: u64,
    },
}

#[derive(Debug, Clone, Serialize)]
#[serde(tag = "type", rename_all = "snake_case")]
enum ServerMsg {
    Welcome {
        peer_id: String,
        virtual_ip: Ipv4Addr,
        peers: Vec<PeerSummary>,
    },
    PeerJoined {
        peer: PeerSummary,
    },
    PeerLeft {
        peer_id: String,
        virtual_ip: Ipv4Addr,
    },
    Signal {
        from_peer_id: String,
        from_ip: Ipv4Addr,
        candidates: Vec<CandidateEndpoint>,
        punch_token: u64,
    },
    Udp {
        from_peer_id: String,
        from_ip: Ipv4Addr,
        src_port: u16,
        dst_port: u16,
        payload_b64: String,
    },
    Pong {
        seq: u64,
        sent_ms: u64,
    },
    Error {
        message: String,
    },
}

#[derive(Clone)]
struct AppState {
    ddb: DdbClient,
    table_name: String,
    required_secret: Option<String>,
    aws_cfg: aws_config::SdkConfig,
}

fn now_epoch_secs() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_secs())
        .unwrap_or(0)
}

fn next_virtual_ip(used: &HashSet<Ipv4Addr>) -> Ipv4Addr {
    for third in 0u8..=254 {
        let start = if third == 0 { 10 } else { 1 };
        for fourth in start..=254 {
            let cand = Ipv4Addr::new(10, 250, third, fourth);
            if !used.contains(&cand) {
                return cand;
            }
        }
    }
    Ipv4Addr::new(10, 250, 254, 254)
}

async fn post_msg(
    apigw: &ApiGwClient,
    ddb: &DdbClient,
    table: &str,
    conn_id: &str,
    msg: &ServerMsg,
) {
    let Ok(body) = serde_json::to_vec(msg) else {
        return;
    };
    let res = apigw
        .post_to_connection()
        .connection_id(conn_id)
        .data(Blob::new(body))
        .send()
        .await;
    if let Err(err) = res {
        let msg_str = err.to_string();
        if msg_str.contains("GoneException") || msg_str.contains("410") {
            let _ = cleanup_connection(ddb, table, conn_id, apigw).await;
        }
    }
}

async fn list_room_peers(
    ddb: &DdbClient,
    table: &str,
    room: &str,
) -> Result<Vec<PeerSummary>, Error> {
    let out = ddb
        .query()
        .table_name(table)
        .key_condition_expression("pk = :pk")
        .expression_attribute_values(":pk", AttributeValue::S(format!("ROOM#{room}")))
        .send()
        .await?;

    let mut peers = Vec::new();
    for item in out.items() {
        let Some(pid) = item.get("peer_id").and_then(|v| v.as_s().ok()) else {
            continue;
        };
        let Some(ip_s) = item.get("virtual_ip").and_then(|v| v.as_s().ok()) else {
            continue;
        };
        let Ok(vip) = ip_s.parse::<Ipv4Addr>() else {
            continue;
        };
        let name = item
            .get("name")
            .and_then(|v| v.as_s().ok())
            .cloned()
            .unwrap_or_else(|| "Player".to_string());
        peers.push(PeerSummary {
            peer_id: pid.clone(),
            virtual_ip: vip,
            name,
        });
    }
    Ok(peers)
}

async fn lookup_connection(
    ddb: &DdbClient,
    table: &str,
    conn_id: &str,
) -> Result<Option<(String, Ipv4Addr, String)>, Error> {
    let out = ddb
        .get_item()
        .table_name(table)
        .key("pk", AttributeValue::S(format!("CONN#{conn_id}")))
        .key("sk", AttributeValue::S("META".to_string()))
        .send()
        .await?;

    let Some(item) = out.item() else {
        return Ok(None);
    };
    let room = item
        .get("room")
        .and_then(|v| v.as_s().ok())
        .cloned()
        .unwrap_or_default();
    let vip = item
        .get("virtual_ip")
        .and_then(|v| v.as_s().ok())
        .and_then(|s| s.parse::<Ipv4Addr>().ok())
        .unwrap_or(Ipv4Addr::new(10, 250, 0, 10));
    let name = item
        .get("name")
        .and_then(|v| v.as_s().ok())
        .cloned()
        .unwrap_or_else(|| "Player".to_string());
    Ok(Some((room, vip, name)))
}

async fn cleanup_connection(
    ddb: &DdbClient,
    table: &str,
    conn_id: &str,
    apigw: &ApiGwClient,
) -> Result<(), Error> {
    let meta = lookup_connection(ddb, table, conn_id).await?;
    let _ = ddb
        .delete_item()
        .table_name(table)
        .key("pk", AttributeValue::S(format!("CONN#{conn_id}")))
        .key("sk", AttributeValue::S("META".to_string()))
        .send()
        .await;

    if let Some((room, vip, _name)) = meta {
        let _ = ddb
            .delete_item()
            .table_name(table)
            .key("pk", AttributeValue::S(format!("ROOM#{room}")))
            .key("sk", AttributeValue::S(format!("CONN#{conn_id}")))
            .send()
            .await;

        let peers = list_room_peers(ddb, table, &room).await.unwrap_or_default();
        let left_msg = ServerMsg::PeerLeft {
            peer_id: conn_id.to_string(),
            virtual_ip: vip,
        };
        for p in peers {
            if p.peer_id != conn_id {
                let Ok(body) = serde_json::to_vec(&left_msg) else {
                    continue;
                };
                let _ = apigw
                    .post_to_connection()
                    .connection_id(&p.peer_id)
                    .data(Blob::new(body))
                    .send()
                    .await;
            }
        }
    }
    Ok(())
}

async fn handle_event(state: AppState, event: LambdaEvent<Value>) -> Result<Value, Error> {
    let payload = event.payload;
    let req_ctx = &payload["requestContext"];
    let route_key = req_ctx["routeKey"].as_str().unwrap_or("");
    let conn_id = req_ctx["connectionId"].as_str().unwrap_or("");
    let domain = req_ctx["domainName"].as_str().unwrap_or("");
    let stage = req_ctx["stage"].as_str().unwrap_or("prod");

    let endpoint_url = format!("https://{domain}/{stage}");
    let apigw_cfg = aws_sdk_apigatewaymanagement::config::Builder::from(&state.aws_cfg)
        .endpoint_url(endpoint_url)
        .build();
    let apigw = ApiGwClient::from_conf(apigw_cfg);

    match route_key {
        "$connect" => Ok(json!({ "statusCode": 200 })),
        "$disconnect" => {
            let _ = cleanup_connection(&state.ddb, &state.table_name, conn_id, &apigw).await;
            Ok(json!({ "statusCode": 200 }))
        }
        _ => {
            let body = payload["body"].as_str().unwrap_or("");
            let msg: ClientMsg = match serde_json::from_str(body) {
                Ok(m) => m,
                Err(e) => {
                    post_msg(
                        &apigw,
                        &state.ddb,
                        &state.table_name,
                        conn_id,
                        &ServerMsg::Error {
                            message: format!("invalid message: {e}"),
                        },
                    )
                    .await;
                    return Ok(json!({ "statusCode": 200 }));
                }
            };

            match msg {
                ClientMsg::Ping { seq, sent_ms } => {
                    post_msg(
                        &apigw,
                        &state.ddb,
                        &state.table_name,
                        conn_id,
                        &ServerMsg::Pong { seq, sent_ms },
                    )
                    .await;
                }
                ClientMsg::Hello { room, name, secret } => {
                    if let Some(ref req_sec) = state.required_secret {
                        if secret.as_deref() != Some(req_sec.as_str()) {
                            post_msg(
                                &apigw,
                                &state.ddb,
                                &state.table_name,
                                conn_id,
                                &ServerMsg::Error {
                                    message: "invalid room secret".to_string(),
                                },
                            )
                            .await;
                            return Ok(json!({ "statusCode": 200 }));
                        }
                    }

                    let room = room.trim().to_string();
                    let name = if name.trim().is_empty() {
                        "Player".to_string()
                    } else {
                        name.trim().chars().take(48).collect()
                    };

                    let existing = list_room_peers(&state.ddb, &state.table_name, &room)
                        .await
                        .unwrap_or_default();
                    let used_ips: HashSet<Ipv4Addr> =
                        existing.iter().map(|p| p.virtual_ip).collect();
                    let my_vip = existing
                        .iter()
                        .find(|p| p.peer_id == conn_id)
                        .map(|p| p.virtual_ip)
                        .unwrap_or_else(|| next_virtual_ip(&used_ips));

                    let ttl = (now_epoch_secs() + TTL_SECS).to_string();

                    let _ = state
                        .ddb
                        .put_item()
                        .table_name(&state.table_name)
                        .item("pk", AttributeValue::S(format!("ROOM#{room}")))
                        .item("sk", AttributeValue::S(format!("CONN#{conn_id}")))
                        .item("peer_id", AttributeValue::S(conn_id.to_string()))
                        .item("virtual_ip", AttributeValue::S(my_vip.to_string()))
                        .item("name", AttributeValue::S(name.clone()))
                        .item("ttl", AttributeValue::N(ttl.clone()))
                        .send()
                        .await;

                    let _ = state
                        .ddb
                        .put_item()
                        .table_name(&state.table_name)
                        .item("pk", AttributeValue::S(format!("CONN#{conn_id}")))
                        .item("sk", AttributeValue::S("META".to_string()))
                        .item("room", AttributeValue::S(room.clone()))
                        .item("virtual_ip", AttributeValue::S(my_vip.to_string()))
                        .item("name", AttributeValue::S(name.clone()))
                        .item("ttl", AttributeValue::N(ttl))
                        .send()
                        .await;

                    let other_peers: Vec<PeerSummary> = existing
                        .into_iter()
                        .filter(|p| p.peer_id != conn_id)
                        .collect();

                    post_msg(
                        &apigw,
                        &state.ddb,
                        &state.table_name,
                        conn_id,
                        &ServerMsg::Welcome {
                            peer_id: conn_id.to_string(),
                            virtual_ip: my_vip,
                            peers: other_peers.clone(),
                        },
                    )
                    .await;

                    let joined = ServerMsg::PeerJoined {
                        peer: PeerSummary {
                            peer_id: conn_id.to_string(),
                            virtual_ip: my_vip,
                            name,
                        },
                    };
                    for p in other_peers {
                        post_msg(&apigw, &state.ddb, &state.table_name, &p.peer_id, &joined).await;
                    }
                }
                ClientMsg::Signal {
                    to,
                    candidates,
                    punch_token,
                } => {
                    if let Ok(Some((room, from_ip, _))) =
                        lookup_connection(&state.ddb, &state.table_name, conn_id).await
                    {
                        let peers = list_room_peers(&state.ddb, &state.table_name, &room)
                            .await
                            .unwrap_or_default();
                        if peers.iter().any(|p| p.peer_id == to) {
                            post_msg(
                                &apigw,
                                &state.ddb,
                                &state.table_name,
                                &to,
                                &ServerMsg::Signal {
                                    from_peer_id: conn_id.to_string(),
                                    from_ip,
                                    candidates,
                                    punch_token,
                                },
                            )
                            .await;
                        }
                    }
                }
                ClientMsg::Udp {
                    to_ip,
                    src_port,
                    dst_port,
                    payload_b64,
                } => {
                    if let Ok(Some((room, from_ip, _))) =
                        lookup_connection(&state.ddb, &state.table_name, conn_id).await
                    {
                        let peers = list_room_peers(&state.ddb, &state.table_name, &room)
                            .await
                            .unwrap_or_default();
                        let fwd = ServerMsg::Udp {
                            from_peer_id: conn_id.to_string(),
                            from_ip,
                            src_port,
                            dst_port,
                            payload_b64,
                        };
                        for p in peers {
                            if p.peer_id == conn_id {
                                continue;
                            }
                            if to_ip.is_none() || to_ip == Some(p.virtual_ip) {
                                post_msg(&apigw, &state.ddb, &state.table_name, &p.peer_id, &fwd)
                                    .await;
                            }
                        }
                    }
                }
            }

            Ok(json!({ "statusCode": 200 }))
        }
    }
}

#[tokio::main]
async fn main() -> Result<(), Error> {
    tracing_subscriber::fmt()
        .with_env_filter(tracing_subscriber::EnvFilter::from_default_env())
        .without_time()
        .init();

    let aws_cfg = aws_config::load_from_env().await;
    let ddb = DdbClient::new(&aws_cfg);
    let table_name =
        std::env::var("CIV5_ROOMS_TABLE").unwrap_or_else(|_| "civ5-turbonet-rooms".to_string());
    let required_secret = std::env::var("CIV5_SECRET")
        .ok()
        .filter(|s| !s.trim().is_empty());

    let state = AppState {
        ddb,
        table_name,
        required_secret,
        aws_cfg,
    };

    lambda_runtime::run(service_fn(move |ev| {
        let st = state.clone();
        async move { handle_event(st, ev).await }
    }))
    .await
}
