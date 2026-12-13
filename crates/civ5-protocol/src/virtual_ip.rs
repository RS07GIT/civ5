use std::net::Ipv4Addr;

/// Virtual private LAN subnet assigned by legacy standalone `civ5-relay`: 10.205.0.0/16.
pub const VIRTUAL_SUBNET_PREFIX: [u8; 2] = [10, 205];

/// Virtual private LAN subnet assigned by the serverless AWS Lambda endpoint: 10.250.0.0/16.
/// Matches `kw-lan-installer`'s AWS API Gateway WebSocket + Lambda architecture.
pub const SERVERLESS_SUBNET_PREFIX: [u8; 2] = [10, 250];

/// Convert a peer ID (1..=65000) to its deterministic virtual LAN IPv4 address.
#[inline]
pub fn virtual_ip_from_peer_id(peer_id: u16) -> Option<Ipv4Addr> {
    if peer_id == 0 || peer_id > 65000 {
        return None;
    }
    let hi = ((peer_id >> 8) & 0xFF) as u8;
    let lo = (peer_id & 0xFF) as u8;
    // Avoid .0.0 and .255.255
    if hi == 255 && lo == 255 {
        return None;
    }
    Some(Ipv4Addr::new(
        VIRTUAL_SUBNET_PREFIX[0],
        VIRTUAL_SUBNET_PREFIX[1],
        hi,
        lo,
    ))
}

/// Extract a peer ID from an IPv4 address if it belongs to our virtual LAN subnet.
#[inline]
pub fn peer_id_from_virtual_ip(ip: Ipv4Addr) -> Option<u16> {
    let octets = ip.octets();
    if octets[0] != VIRTUAL_SUBNET_PREFIX[0] || octets[1] != VIRTUAL_SUBNET_PREFIX[1] {
        return None;
    }
    let id = ((octets[2] as u16) << 8) | (octets[3] as u16);
    if id == 0 || id > 65000 {
        return None;
    }
    Some(id)
}

/// True if the IPv4 address falls inside the serverless AWS Lambda virtual subnet (`10.250.0.0/16`).
#[inline]
pub fn is_serverless_virtual_ip(ip: Ipv4Addr) -> bool {
    let o = ip.octets();
    o[0] == SERVERLESS_SUBNET_PREFIX[0] && o[1] == SERVERLESS_SUBNET_PREFIX[1]
}

/// True if the IPv4 address falls inside either our serverless (`10.250.0.0/16`)
/// or legacy relay (`10.205.0.0/16`) virtual LAN subnet.
#[inline]
pub fn is_virtual_lan_ip(ip: Ipv4Addr) -> bool {
    let o = ip.octets();
    (o[0] == SERVERLESS_SUBNET_PREFIX[0] && o[1] == SERVERLESS_SUBNET_PREFIX[1])
        || (o[0] == VIRTUAL_SUBNET_PREFIX[0] && o[1] == VIRTUAL_SUBNET_PREFIX[1])
}

/// True if the IPv4 address is a limited or subnet broadcast address.
#[inline]
pub fn is_broadcast_ipv4(ip: Ipv4Addr) -> bool {
    let o = ip.octets();
    ip == Ipv4Addr::BROADCAST
        || (o[0] == SERVERLESS_SUBNET_PREFIX[0]
            && o[1] == SERVERLESS_SUBNET_PREFIX[1]
            && o[2] == 255
            && o[3] == 255)
        || (o[0] == VIRTUAL_SUBNET_PREFIX[0]
            && o[1] == VIRTUAL_SUBNET_PREFIX[1]
            && o[2] == 255
            && o[3] == 255)
        || o[3] == 255
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn round_trip_peer_ids() {
        for id in [1u16, 2, 42, 255, 256, 1024, 65000] {
            let ip = virtual_ip_from_peer_id(id).expect("valid peer id");
            assert!(is_virtual_lan_ip(ip));
            assert_eq!(peer_id_from_virtual_ip(ip), Some(id));
        }
        assert_eq!(virtual_ip_from_peer_id(0), None);
        assert_eq!(virtual_ip_from_peer_id(65001), None);
        assert_eq!(peer_id_from_virtual_ip(Ipv4Addr::new(192, 168, 1, 5)), None);
    }

    #[test]
    fn broadcast_detection() {
        assert!(is_broadcast_ipv4(Ipv4Addr::BROADCAST));
        assert!(is_broadcast_ipv4(Ipv4Addr::new(10, 205, 255, 255)));
        assert!(is_broadcast_ipv4(Ipv4Addr::new(10, 250, 255, 255)));
        assert!(is_broadcast_ipv4(Ipv4Addr::new(192, 168, 1, 255)));
        assert!(!is_broadcast_ipv4(Ipv4Addr::new(10, 205, 0, 2)));
        assert!(!is_broadcast_ipv4(Ipv4Addr::new(10, 250, 0, 10)));
        assert!(is_serverless_virtual_ip(Ipv4Addr::new(10, 250, 0, 10)));
        assert!(is_virtual_lan_ip(Ipv4Addr::new(10, 250, 0, 10)));
        assert!(!is_serverless_virtual_ip(Ipv4Addr::new(10, 205, 0, 1)));
    }
}
