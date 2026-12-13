//! Reusable Civilization V `.Civ5Map` parser, writer, and hex-grid upscaler.
//!
//! Supports `.Civ5Map` v11/v12 files (with or without scenario tail):
//! - Odd-r hex coordinate resampling with hex-neighbor coastline/terrain smoothing
//!   and chokepoint/strait preservation
//! - Dual-vertex continuous river edge re-routing (`W_OF_RIVER`, `NW_OF_RIVER`,
//!   `NE_OF_RIVER` + flow bits `RIVER_FLOW_S`, `RIVER_FLOW_NE`, `RIVER_FLOW_NW`)
//! - Balanced resource redistribution respecting terrain/water compatibility
//! - Scaled starting locations (both embedded `START_POS_MAJOR`/`START_POS_MINOR`
//!   flags and optional YnAEMP TSL XML files).

use serde::Serialize;
use std::collections::{BinaryHeap, HashMap, HashSet};
use std::cmp::Ordering;
use std::fs;
use std::path::Path;

pub const INVALID_U8: u8 = 0xFF;

// PlotMapData::PlotFlags
pub const FLAG_W_OF_RIVER: u8 = 0x01;
pub const FLAG_NW_OF_RIVER: u8 = 0x02;
pub const FLAG_NE_OF_RIVER: u8 = 0x04;
pub const FLAG_RIVER_FLOW_S: u8 = 0x08;
pub const FLAG_RIVER_FLOW_NE: u8 = 0x10;
pub const FLAG_RIVER_FLOW_NW: u8 = 0x20;
pub const FLAG_START_POS_MAJOR: u8 = 0x40;
pub const FLAG_START_POS_MINOR: u8 = 0x80;

// PlotMapData::PlotHeight
pub const ELEV_FLAT: u8 = 0;
pub const ELEV_HILLS: u8 = 1;
pub const ELEV_MOUNTAINS: u8 = 2;

// Map Settings bitflags (matches CvWorldBuilderMap::MapFlags)
pub const SETTING_WORLD_WRAP_X: u32 = 0x01;
pub const SETTING_RANDOM_RESOURCES: u32 = 0x02;
pub const SETTING_RANDOM_GOODIES: u32 = 0x04;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct PlotData {
    pub terrain: u8,
    pub resource: u8,
    pub feature: u8,
    pub flags: u8,
    pub elevation: u8,
    pub continent: u8,
    pub natural_wonder: u8,
    pub resource_amount: u8,
}

impl Default for PlotData {
    fn default() -> Self {
        Self {
            terrain: 0,
            resource: INVALID_U8,
            feature: INVALID_U8,
            flags: 0,
            elevation: ELEV_FLAT,
            continent: 0,
            natural_wonder: INVALID_U8,
            resource_amount: 0,
        }
    }
}

impl PlotData {
    pub fn from_bytes(b: &[u8]) -> Self {
        Self {
            terrain: b[0],
            resource: b[1],
            feature: b[2],
            flags: b[3],
            elevation: b[4],
            continent: b[5],
            natural_wonder: b[6],
            resource_amount: b[7],
        }
    }

    pub fn to_bytes(self) -> [u8; 8] {
        [
            self.terrain,
            self.resource,
            self.feature,
            self.flags,
            self.elevation,
            self.continent,
            self.natural_wonder,
            self.resource_amount,
        ]
    }
}

#[derive(Debug, Clone)]
pub struct Civ5Map {
    pub version: u8,
    pub has_scenario: bool,
    pub width: u32,
    pub height: u32,
    pub players: u8,
    pub settings: u32,
    pub terrains: Vec<String>,
    pub features: Vec<String>,
    pub natural_wonders: Vec<String>,
    pub resources: Vec<String>,
    pub mod_data: Vec<u8>,
    pub map_name: String,
    pub description: String,
    pub world_size: Vec<u8>,
    pub plots: Vec<PlotData>,
    /// Scenario metadata header (bytes between PlotMapData and PlotScenarioData)
    /// preserved verbatim when `has_scenario == true` so the file matches WorldBuilder v12.
    pub scenario_preamble: Vec<u8>,
}

impl Civ5Map {
    pub fn wrap_x(&self) -> bool {
        (self.settings & SETTING_WORLD_WRAP_X) != 0
    }

    pub fn load(path: &Path) -> Result<Self, String> {
        let data = fs::read(path)
            .map_err(|e| format!("failed to read {}: {e}", path.display()))?;
        Self::from_bytes(&data)
    }

    pub fn save(&self, path: &Path) -> Result<(), String> {
        if let Some(parent) = path.parent() {
            if !parent.as_os_str().is_empty() {
                let _ = fs::create_dir_all(parent);
            }
        }
        let bytes = self.to_bytes();
        fs::write(path, bytes)
            .map_err(|e| format!("failed to write {}: {e}", path.display()))
    }

    pub fn from_bytes(data: &[u8]) -> Result<Self, String> {
        if data.len() < 42 {
            return Err("file too small to be a .Civ5Map".into());
        }
        let raw_ver = data[0];
        let has_scenario = (raw_ver & 0x80) != 0;
        let version = raw_ver & 0x0F;
        if version < 7 || version > 15 {
            return Err(format!("unsupported .Civ5Map version: {version} (raw 0x{raw_ver:02x})"));
        }

        let read_u32 = |off: usize| -> Result<u32, String> {
            let slice = data
                .get(off..off + 4)
                .ok_or_else(|| format!("unexpected EOF reading u32 at {off}"))?;
            Ok(u32::from_le_bytes([slice[0], slice[1], slice[2], slice[3]]))
        };

        let width = read_u32(1)?;
        let height = read_u32(5)?;
        let players = data[9];
        let settings = read_u32(10)?;
        let terrain_len = read_u32(14)? as usize;
        let feature_len = read_u32(18)? as usize;
        let wonder_len = read_u32(22)? as usize;
        let resource_len = read_u32(26)? as usize;
        let mod_data_len = read_u32(30)? as usize;
        let map_name_len = read_u32(34)? as usize;
        let desc_len = read_u32(38)? as usize;

        let mut off = 42usize;
        let mut take = |len: usize, label: &str| -> Result<&[u8], String> {
            let end = off
                .checked_add(len)
                .ok_or_else(|| format!("length overflow for {label}"))?;
            let slice = data
                .get(off..end)
                .ok_or_else(|| format!("unexpected EOF reading {label} ({len} bytes at {off})"))?;
            off = end;
            Ok(slice)
        };

        let terrains = split_nul_strings(take(terrain_len, "terrains")?);
        let features = split_nul_strings(take(feature_len, "features")?);
        let natural_wonders = split_nul_strings(take(wonder_len, "natural_wonders")?);
        let resources = split_nul_strings(take(resource_len, "resources")?);
        let mod_data = take(mod_data_len, "mod_data")?.to_vec();
        let map_name = String::from_utf8_lossy(take(map_name_len, "map_name")?)
            .trim_end_matches('\0')
            .to_string();
        let description = String::from_utf8_lossy(take(desc_len, "description")?)
            .trim_end_matches('\0')
            .to_string();

        let world_size = if version >= 11 {
            let ws_len_bytes = take(4, "world_size_len")?;
            let ws_len = u32::from_le_bytes([
                ws_len_bytes[0],
                ws_len_bytes[1],
                ws_len_bytes[2],
                ws_len_bytes[3],
            ]) as usize;
            take(ws_len, "world_size")?.to_vec()
        } else {
            Vec::new()
        };

        let plot_count = (width as usize)
            .checked_mul(height as usize)
            .ok_or_else(|| "map dimensions overflow".to_string())?;
        let plot_bytes = take(plot_count * 8, "plot_data")?;
        let mut plots = Vec::with_capacity(plot_count);
        for chunk in plot_bytes.chunks_exact(8) {
            plots.push(PlotData::from_bytes(chunk));
        }

        let scenario_preamble = if has_scenario && data.len() >= off + plot_count * 8 {
            let preamble_end = data.len() - plot_count * 8;
            data[off..preamble_end].to_vec()
        } else {
            Vec::new()
        };

        Ok(Self {
            version,
            has_scenario: has_scenario && !scenario_preamble.is_empty(),
            width,
            height,
            players,
            settings,
            terrains,
            features,
            natural_wonders,
            resources,
            mod_data,
            map_name,
            description,
            world_size,
            plots,
            scenario_preamble,
        })
    }

    pub fn to_bytes(&self) -> Vec<u8> {
        let terrain_bytes = join_nul_strings(&self.terrains);
        let feature_bytes = join_nul_strings(&self.features);
        let wonder_bytes = join_nul_strings(&self.natural_wonders);
        let resource_bytes = join_nul_strings(&self.resources);
        let mut name_bytes = self.map_name.as_bytes().to_vec();
        name_bytes.push(0);
        let mut desc_bytes = self.description.as_bytes().to_vec();
        desc_bytes.push(0);

        let plot_count = (self.width as usize) * (self.height as usize);
        let emit_scenario = self.has_scenario && !self.scenario_preamble.is_empty();
        let raw_ver = (self.version & 0x0F) | if emit_scenario { 0x80 } else { 0x00 };

        let mut out = Vec::with_capacity(
            2048 + plot_count * if emit_scenario { 16 } else { 8 } + self.scenario_preamble.len(),
        );
        out.push(raw_ver);
        out.extend_from_slice(&self.width.to_le_bytes());
        out.extend_from_slice(&self.height.to_le_bytes());
        out.push(self.players);
        out.extend_from_slice(&self.settings.to_le_bytes());
        out.extend_from_slice(&(terrain_bytes.len() as u32).to_le_bytes());
        out.extend_from_slice(&(feature_bytes.len() as u32).to_le_bytes());
        out.extend_from_slice(&(wonder_bytes.len() as u32).to_le_bytes());
        out.extend_from_slice(&(resource_bytes.len() as u32).to_le_bytes());
        out.extend_from_slice(&(self.mod_data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(name_bytes.len() as u32).to_le_bytes());
        out.extend_from_slice(&(desc_bytes.len() as u32).to_le_bytes());

        out.extend_from_slice(&terrain_bytes);
        out.extend_from_slice(&feature_bytes);
        out.extend_from_slice(&wonder_bytes);
        out.extend_from_slice(&resource_bytes);
        out.extend_from_slice(&self.mod_data);
        out.extend_from_slice(&name_bytes);
        out.extend_from_slice(&desc_bytes);

        if self.version >= 11 {
            let ws = if self.world_size.is_empty() {
                let mut buf = vec![0u8; 64];
                let tag = b"WORLDSIZE_HUGE";
                buf[..tag.len()].copy_from_slice(tag);
                buf
            } else {
                self.world_size.clone()
            };
            out.extend_from_slice(&(ws.len() as u32).to_le_bytes());
            out.extend_from_slice(&ws);
        }

        for p in &self.plots {
            out.extend_from_slice(&p.to_bytes());
        }

        if emit_scenario {
            out.extend_from_slice(&self.scenario_preamble);
            // Emit blank PlotScenarioData (all 0xFF = no city, no unit, no culture/imp/route)
            out.resize(out.len() + plot_count * 8, 0xFF);
        }

        out
    }

    pub fn plot(&self, x: u32, y: u32) -> &PlotData {
        &self.plots[(y * self.width + x) as usize]
    }

    pub fn terrain_index(&self, name: &str) -> Option<u8> {
        self.terrains.iter().position(|t| t == name).map(|i| i as u8)
    }

    pub fn feature_index(&self, name: &str) -> Option<u8> {
        self.features.iter().position(|f| f == name).map(|i| i as u8)
    }

    pub fn is_water_terrain(&self, t: u8) -> bool {
        self.terrains
            .get(t as usize)
            .map(|s| s == "TERRAIN_COAST" || s == "TERRAIN_OCEAN")
            .unwrap_or(false)
    }
}

fn split_nul_strings(bytes: &[u8]) -> Vec<String> {
    bytes
        .split(|&b| b == 0)
        .filter(|s| !s.is_empty())
        .map(|s| String::from_utf8_lossy(s).into_owned())
        .collect()
}

fn join_nul_strings(strings: &[String]) -> Vec<u8> {
    let mut out = Vec::new();
    for s in strings {
        out.extend_from_slice(s.as_bytes());
        out.push(0);
    }
    out
}

#[derive(Debug, Clone, Serialize)]
pub struct TslEntry {
    pub civ_type: String,
    pub is_minor: bool,
    pub src_x: u32,
    pub src_y: u32,
    pub dst_x: u32,
    pub dst_y: u32,
}

#[derive(Debug, Clone)]
pub struct RawTslEntry {
    pub civ_type: String,
    pub is_minor: bool,
    pub x: u32,
    pub y: u32,
}

/// Parse YnAEMP XML start position file (e.g. `CivilizationsStartPos.xml` or `MinorCivStartPos.xml`)
/// extracting `<Row>` entries inside the matching table tag (default `"YagemStartPosition"`).
pub fn parse_ynaemp_tsl_xml(
    xml: &str,
    table_substr: &str,
    is_minor: bool,
) -> Vec<RawTslEntry> {
    let mut entries = Vec::new();
    let mut in_table = false;
    let mut in_row = false;
    let mut cur_type: Option<String> = None;
    let mut cur_x: Option<u32> = None;
    let mut cur_y: Option<u32> = None;

    for raw_line in xml.lines() {
        let line = raw_line.trim();
        if !in_table {
            if line.starts_with('<') && !line.starts_with("</") && line.contains(table_substr) {
                in_table = true;
            }
            continue;
        }
        if line.starts_with("</") && line.contains(table_substr) {
            break;
        }
        if line.contains("<Row") || line.contains("<Replace") {
            in_row = true;
            cur_type = None;
            cur_x = None;
            cur_y = None;
        }
        if in_row {
            if let Some(v) = extract_xml_tag(line, "Type") {
                cur_type = Some(v);
            }
            if let Some(v) = extract_xml_tag(line, "X") {
                cur_x = v.parse::<u32>().ok();
            }
            if let Some(v) = extract_xml_tag(line, "Y") {
                cur_y = v.parse::<u32>().ok();
            }
            if line.contains("</Row>") || line.contains("</Replace>") {
                if let (Some(t), Some(x), Some(y)) = (cur_type.take(), cur_x.take(), cur_y.take()) {
                    entries.push(RawTslEntry {
                        civ_type: t,
                        is_minor,
                        x,
                        y,
                    });
                }
                in_row = false;
            }
        }
    }
    entries
}

fn extract_xml_tag(line: &str, tag: &str) -> Option<String> {
    let open = format!("<{tag}>");
    let close = format!("</{tag}>");
    let start = line.find(&open)? + open.len();
    let end = line[start..].find(&close)? + start;
    Some(line[start..end].trim().to_string())
}

#[derive(Debug, Clone)]
pub struct ScaleOptions {
    pub target_width: u32,
    pub target_height: u32,
    pub smooth_passes: u32,
    pub preserve_chokepoints: bool,
    pub map_name: Option<String>,
    pub description: Option<String>,
    pub seed: u64,
    pub tsl_entries: Vec<RawTslEntry>,
}

#[derive(Debug, Clone, Serialize)]
pub struct ScaleReport {
    pub src_width: u32,
    pub src_height: u32,
    pub src_plots: u32,
    pub dst_width: u32,
    pub dst_height: u32,
    pub dst_plots: u32,
    pub area_ratio: f64,
    pub src_land_plots: u32,
    pub dst_land_plots: u32,
    pub src_river_edges: u32,
    pub dst_river_edges: u32,
    pub src_resources: u32,
    pub dst_resources: u32,
    pub src_wonders: u32,
    pub dst_wonders: u32,
    pub major_starts_placed: u32,
    pub minor_starts_placed: u32,
    pub tsl_scaled: Vec<TslEntry>,
    pub warnings: Vec<String>,
}

/// 6 hex neighbors in odd-r offset coordinates (y=0 South, odd y shifted +0.5 east),
/// ordered clockwise: E, SE, SW, W, NW, NE.
fn hex_neighbors(x: u32, y: u32, w: u32, h: u32, wrap_x: bool) -> [Option<(u32, u32)>; 6] {
    let odd = (y & 1) as i32;
    let offsets: [(i32, i32); 6] = [
        (1, 0),          // E
        (odd, -1),       // SE
        (odd - 1, -1),   // SW
        (-1, 0),         // W
        (odd - 1, 1),    // NW
        (odd, 1),        // NE
    ];
    let mut out = [None; 6];
    for (i, (dx, dy)) in offsets.iter().enumerate() {
        let ny = y as i32 + dy;
        if ny < 0 || ny >= h as i32 {
            continue;
        }
        let mut nx = x as i32 + dx;
        if wrap_x {
            nx = nx.rem_euclid(w as i32);
        } else if nx < 0 || nx >= w as i32 {
            continue;
        }
        out[i] = Some((nx as u32, ny as u32));
    }
    out
}

fn hex_world_xy(x: u32, y: u32) -> (f64, f64) {
    (x as f64 + 0.5 * ((y & 1) as f64), y as f64)
}

fn hex_dist_wrapped(x1: u32, y1: u32, x2: u32, y2: u32, w: u32, wrap_x: bool) -> f64 {
    let (wx1, wy1) = hex_world_xy(x1, y1);
    let (wx2, wy2) = hex_world_xy(x2, y2);
    let mut dx = (wx1 - wx2).abs();
    if wrap_x {
        dx = dx.min(w as f64 - dx);
    }
    let dy = (wy1 - wy2) * 0.8660254037844386;
    (dx * dx + dy * dy).sqrt()
}

/// Deterministic tiny hash for tie-breaking without external RNG crates.
fn det_hash(seed: u64, a: u32, b: u32) -> u64 {
    let mut x = seed ^ ((a as u64).wrapping_mul(0x9E37_79B9_7F4A_7C15)) ^ ((b as u64).rotate_left(17));
    x = (x ^ (x >> 30)).wrapping_mul(0xBF58_476D_1CE4_E5B9);
    x = (x ^ (x >> 27)).wrapping_mul(0x94D0_49BB_1331_11EB);
    x ^ (x >> 31)
}

pub fn scale_map(src: &Civ5Map, opts: &ScaleOptions) -> Result<(Civ5Map, ScaleReport), String> {
    let sw = src.width;
    let sh = src.height;
    let dw = opts.target_width;
    let dh = opts.target_height;
    if sw == 0 || sh == 0 || dw < 8 || dh < 8 {
        return Err(format!("invalid map dimensions: {sw}x{sh} -> {dw}x{dh}"));
    }

    let wrap_x = src.wrap_x();
    let coast_t = src.terrain_index("TERRAIN_COAST").unwrap_or(5);
    let ocean_t = src.terrain_index("TERRAIN_OCEAN").unwrap_or(6);
    let desert_t = src.terrain_index("TERRAIN_DESERT");
    let snow_t = src.terrain_index("TERRAIN_SNOW");
    let ice_f = src.feature_index("FEATURE_ICE");
    let flood_f = src.feature_index("FEATURE_FLOOD_PLAINS");
    let oasis_f = src.feature_index("FEATURE_OASIS");
    let atoll_f = src.feature_index("FEATURE_ATOLL");
    let marsh_f = src.feature_index("FEATURE_MARSH");
    let forest_f = src.feature_index("FEATURE_FOREST");
    let jungle_f = src.feature_index("FEATURE_JUNGLE");

    let mut warnings = Vec::new();
    let dst_plots_count = dw * dh;
    if dst_plots_count > 32768 {
        warnings.push(format!(
            "Output map has {dst_plots_count} plots (> 32,768): exceeds CivilizationV_DX11.exe's static StrategicViewMap[32768] (.bss 0x00C4FED0) array and signed 16-bit plot indices; recommend <= 32,760 plots (e.g. 252x130)."
        ));
    }
    if dw > 200 || dh > 200 {
        if dw <= 255 && dh <= 156 {
            warnings.push(format!(
                "Output map {dw}x{dh} exceeds vanilla 200x200 EXE CultureBorders grid: requires Civ5TurboNet msimg32.dll [engine_limits] unlock_large_maps = true (supports up to 255x156)."
            ));
        } else {
            warnings.push(format!(
                "Output map {dw}x{dh} exceeds patched 255x156 CivilizationV_DX11.exe inline HexGrid limit; in-game rendering may clip or crash."
            ));
        }
    }

    let sx_scale = sw as f64 / dw as f64;
    let sy_scale = sh as f64 / dh as f64;

    // Precompute source land flags & stats
    let src_is_water: Vec<bool> = src
        .plots
        .iter()
        .map(|p| src.is_water_terrain(p.terrain))
        .collect();
    let src_land_plots = src_is_water.iter().filter(|&&w| !w).count() as u32;

    // -------------------------------------------------------------------------
    // Step 1: Smooth hex-space terrain + elevation + continent + feature sample
    // -------------------------------------------------------------------------
    let mut dst_plots = vec![PlotData::default(); dst_plots_count as usize];
    let mut dst_is_water = vec![false; dst_plots_count as usize];

    for dy in 0..dh {
        for dx in 0..dw {
            let (dwx, dwy) = hex_world_xy(dx, dy);
            let swx = dwx * sx_scale;
            let swy = dwy * sy_scale;

            // Gather candidate source hexes within radius 1.35 around (swx, swy)
            let sy_center = swy.round().clamp(0.0, (sh - 1) as f64) as i32;
            let mut land_weight = 0.0f64;
            let mut water_weight = 0.0f64;
            let mut best_dist = f64::MAX;
            let mut nearest_plot = src.plots[0];
            let mut land_terrain_weights = [0.0f64; 16];
            let mut water_terrain_weights = [0.0f64; 16];
            let mut continent_weights = [0.0f64; 16];

            for sy_i in (sy_center - 1).max(0)..=(sy_center + 1).min(sh as i32 - 1) {
                let sy_u = sy_i as u32;
                let row_shift = 0.5 * ((sy_u & 1) as f64);
                let sx_center = (swx - row_shift).round() as i32;
                for sx_raw in (sx_center - 1)..=(sx_center + 1) {
                    let sx_u = if wrap_x {
                        sx_raw.rem_euclid(sw as i32) as u32
                    } else if sx_raw < 0 || sx_raw >= sw as i32 {
                        continue;
                    } else {
                        sx_raw as u32
                    };
                    let (cx, cy) = hex_world_xy(sx_u, sy_u);
                    let mut ddx = (cx - swx).abs();
                    if wrap_x {
                        ddx = ddx.min(sw as f64 - ddx);
                    }
                    let ddy = (cy - swy) * 0.8660254037844386;
                    let dist2 = ddx * ddx + ddy * ddy;
                    let idx = (sy_u * sw + sx_u) as usize;
                    let sp = src.plots[idx];
                    if dist2 < best_dist {
                        best_dist = dist2;
                        nearest_plot = sp;
                    }
                    // Smooth Gaussian kernel in hex space eliminates blocky 2x2 staircases
                    let wgt = (-dist2 * 3.2).exp();
                    let t_idx = (sp.terrain as usize).min(15);
                    let c_idx = (sp.continent as usize).min(15);
                    continent_weights[c_idx] += wgt;
                    if src_is_water[idx] {
                        water_weight += wgt;
                        water_terrain_weights[t_idx] += wgt;
                    } else {
                        land_weight += wgt;
                        land_terrain_weights[t_idx] += wgt;
                    }
                }
            }

            let is_water = water_weight > land_weight;
            let terrain = if is_water {
                argmax_slice(&water_terrain_weights).unwrap_or(ocean_t as usize) as u8
            } else {
                argmax_slice(&land_terrain_weights).unwrap_or(0) as u8
            };
            let continent = argmax_slice(&continent_weights).unwrap_or(0) as u8;

            let mut dp = PlotData {
                terrain,
                resource: INVALID_U8,
                feature: INVALID_U8,
                flags: 0,
                elevation: if is_water { ELEV_FLAT } else { nearest_plot.elevation },
                continent,
                natural_wonder: INVALID_U8,
                resource_amount: 0,
            };

            // Transfer compatible non-flood-plain features from nearest source tile
            if nearest_plot.feature != INVALID_U8 && Some(nearest_plot.feature) != flood_f {
                let f = nearest_plot.feature;
                let ok = if is_water {
                    Some(f) == ice_f || Some(f) == atoll_f
                } else {
                    Some(f) != ice_f && Some(f) != atoll_f
                };
                if ok {
                    dp.feature = f;
                }
            }

            let di = (dy * dw + dx) as usize;
            dst_plots[di] = dp;
            dst_is_water[di] = is_water;
        }
    }

    // -------------------------------------------------------------------------
    // Step 2: Hex-neighbor coastline & terrain smoothing (chokepoint-preserving)
    // -------------------------------------------------------------------------
    for _pass in 0..opts.smooth_passes {
        let prev_water = dst_is_water.clone();
        let prev_plots = dst_plots.clone();

        for dy in 1..(dh - 1) {
            for dx in 0..dw {
                let di = (dy * dw + dx) as usize;
                let cur_water = prev_water[di];
                let nbs = hex_neighbors(dx, dy, dw, dh, wrap_x);
                let mut same_count = 0u32;
                let mut opp_count = 0u32;
                let mut ring = [false; 6];
                for (i, nb) in nbs.iter().enumerate() {
                    if let Some((nx, ny)) = nb {
                        let w_nb = prev_water[(ny * dw + nx) as usize];
                        ring[i] = w_nb;
                        if w_nb == cur_water {
                            same_count += 1;
                        } else {
                            opp_count += 1;
                        }
                    }
                }

                // Only flip isolated spikes (>=5 of 6 neighbors are the opposite type),
                // and NEVER flip if doing so disconnects a strait or land bridge!
                if opp_count >= 5 && same_count <= 1 {
                    if opts.preserve_chokepoints && count_ring_transitions(&ring) > 2 {
                        continue;
                    }
                    dst_is_water[di] = !cur_water;
                    if dst_is_water[di] {
                        dst_plots[di].terrain = coast_t;
                        dst_plots[di].elevation = ELEV_FLAT;
                        if dst_plots[di].feature != INVALID_U8
                            && Some(dst_plots[di].feature) != ice_f
                            && Some(dst_plots[di].feature) != atoll_f
                        {
                            dst_plots[di].feature = INVALID_U8;
                        }
                    } else {
                        // Adopt majority land terrain of neighbors
                        let mut counts = [0u32; 16];
                        for nb in nbs.iter().flatten() {
                            let ni = (nb.1 * dw + nb.0) as usize;
                            if !prev_water[ni] {
                                counts[(prev_plots[ni].terrain as usize).min(15)] += 1;
                            }
                        }
                        dst_plots[di].terrain =
                            argmax_u32(&counts).unwrap_or(0) as u8;
                        dst_plots[di].feature = INVALID_U8;
                    }
                }
            }
        }
    }

    // Thin solid mountain clumps (if all 6 neighbors are mountains, keep ridge peaks
    // and turn flat-adjacent outer ring edges selectively to Hills for realistic passes).
    let elev_snap: Vec<u8> = dst_plots.iter().map(|p| p.elevation).collect();
    for dy in 1..(dh - 1) {
        for dx in 0..dw {
            let di = (dy * dw + dx) as usize;
            if dst_is_water[di] || elev_snap[di] != ELEV_MOUNTAINS {
                continue;
            }
            let nbs = hex_neighbors(dx, dy, dw, dh, wrap_x);
            let mtn_nbs = nbs
                .iter()
                .flatten()
                .filter(|&&(nx, ny)| elev_snap[(ny * dw + nx) as usize] == ELEV_MOUNTAINS)
                .count();
            let flat_nbs = nbs
                .iter()
                .flatten()
                .filter(|&&(nx, ny)| {
                    let ni = (ny * dw + nx) as usize;
                    !dst_is_water[ni] && elev_snap[ni] == ELEV_FLAT
                })
                .count();
            // Thin overly thick blobs on the fringe while preserving 1-tile ridges
            if mtn_nbs >= 3 && flat_nbs >= 2 && (det_hash(opts.seed, dx, dy) & 3) == 0 {
                dst_plots[di].elevation = ELEV_HILLS;
            }
        }
    }

    // Coast / Ocean consistency pass:
    // Any water tile adjacent to land MUST be TERRAIN_COAST.
    for dy in 0..dh {
        for dx in 0..dw {
            let di = (dy * dw + dx) as usize;
            if !dst_is_water[di] {
                continue;
            }
            let adj_land = hex_neighbors(dx, dy, dw, dh, wrap_x)
                .iter()
                .flatten()
                .any(|&(nx, ny)| !dst_is_water[(ny * dw + nx) as usize]);
            if adj_land {
                dst_plots[di].terrain = coast_t;
            } else if dst_plots[di].terrain != coast_t && dst_plots[di].terrain != ocean_t {
                dst_plots[di].terrain = ocean_t;
            }
        }
    }

    // Feature validity cleanup
    for dy in 0..dh {
        for dx in 0..dw {
            let di = (dy * dw + dx) as usize;
            let f = dst_plots[di].feature;
            if f == INVALID_U8 {
                continue;
            }
            let water = dst_is_water[di];
            let elev = dst_plots[di].elevation;
            let terr = dst_plots[di].terrain;
            let valid = if Some(f) == ice_f {
                water
            } else if Some(f) == atoll_f {
                water && terr == coast_t
            } else if Some(f) == oasis_f {
                !water && elev == ELEV_FLAT && Some(terr) == desert_t
            } else if Some(f) == marsh_f {
                !water && elev == ELEV_FLAT
            } else if Some(f) == forest_f || Some(f) == jungle_f {
                !water && elev != ELEV_MOUNTAINS && Some(terr) != desert_t && Some(terr) != snow_t
            } else {
                !water && elev != ELEV_MOUNTAINS
            };
            if !valid {
                dst_plots[di].feature = INVALID_U8;
            }
        }
    }

    // -------------------------------------------------------------------------
    // Step 3: Continuous Dual-Vertex River Edge Re-Routing
    // -------------------------------------------------------------------------
    let (src_river_edges, dst_river_edges) = reroute_rivers(
        src,
        dw,
        dh,
        wrap_x,
        &dst_is_water,
        &mut dst_plots,
    );

    // Re-apply Flood Plains onto flat Desert tiles adjacent to rerouted rivers
    // if the source tile was Flood Plains.
    if let Some(ff) = flood_f {
        for dy in 0..dh {
            for dx in 0..dw {
                let di = (dy * dw + dx) as usize;
                if dst_is_water[di]
                    || dst_plots[di].elevation != ELEV_FLAT
                    || Some(dst_plots[di].terrain) != desert_t
                    || dst_plots[di].feature != INVALID_U8
                {
                    continue;
                }
                if plot_touches_river(&dst_plots, dx, dy, dw, dh, wrap_x) {
                    let (dwx, dwy) = hex_world_xy(dx, dy);
                    let sy = (dwy * sy_scale).round().clamp(0.0, (sh - 1) as f64) as u32;
                    let sx_raw = (dwx * sx_scale - 0.5 * ((sy & 1) as f64)).round() as i32;
                    let sx = if wrap_x {
                        sx_raw.rem_euclid(sw as i32) as u32
                    } else {
                        sx_raw.clamp(0, sw as i32 - 1) as u32
                    };
                    if src.plot(sx, sy).feature == ff {
                        dst_plots[di].feature = ff;
                    }
                }
            }
        }
    }

    // -------------------------------------------------------------------------
    // Step 4: Natural Wonders (place each original wonder ONCE at scaled centroid)
    // -------------------------------------------------------------------------
    let (src_wonders, dst_wonders) =
        transfer_natural_wonders(src, dw, dh, wrap_x, &dst_is_water, &mut dst_plots);

    // -------------------------------------------------------------------------
    // Step 5: Balanced Resource Redistribution (for maps with embedded resources)
    // -------------------------------------------------------------------------
    let (src_resources, dst_resources) = redistribute_resources(
        src,
        dw,
        dh,
        wrap_x,
        opts.seed,
        &dst_is_water,
        &mut dst_plots,
    );

    // -------------------------------------------------------------------------
    // Step 6: Scaled Starting Locations (embedded flags + optional YnAEMP TSL)
    // -------------------------------------------------------------------------
    let (major_starts_placed, minor_starts_placed, tsl_scaled) = place_scaled_starts(
        src,
        dw,
        dh,
        wrap_x,
        &opts.tsl_entries,
        &dst_is_water,
        &mut dst_plots,
    );

    let dst_land_plots = dst_is_water.iter().filter(|&&w| !w).count() as u32;

    let mut out_map = src.clone();
    out_map.width = dw;
    out_map.height = dh;
    out_map.plots = dst_plots;
    // If input map had no pre-placed resources (e.g., YnAEMP blank maps), ensure
    // Civ 5's WorldBuilderRandomItems.lua populates balanced resources & ruins.
    if src_resources == 0 {
        out_map.settings |= SETTING_RANDOM_RESOURCES | SETTING_RANDOM_GOODIES;
    }
    out_map.map_name = opts
        .map_name
        .clone()
        .unwrap_or_else(|| format!("{} ({}x{})", src.map_name.trim(), dw, dh));
    out_map.description = opts.description.clone().unwrap_or_else(|| {
        format!(
            "Upscaled by Civ5TurboNet from {}x{} to {}x{} ({:.2}x area). {}",
            sw,
            sh,
            dw,
            dh,
            (dst_plots_count as f64) / ((sw * sh) as f64),
            src.description.trim()
        )
    });

    let report = ScaleReport {
        src_width: sw,
        src_height: sh,
        src_plots: sw * sh,
        dst_width: dw,
        dst_height: dh,
        dst_plots: dst_plots_count,
        area_ratio: (dst_plots_count as f64) / ((sw * sh) as f64),
        src_land_plots,
        dst_land_plots,
        src_river_edges,
        dst_river_edges,
        src_resources,
        dst_resources,
        src_wonders,
        dst_wonders,
        major_starts_placed,
        minor_starts_placed,
        tsl_scaled,
        warnings,
    };

    Ok((out_map, report))
}

fn argmax_slice(vals: &[f64]) -> Option<usize> {
    let mut best_i = None;
    let mut best_v = -1.0f64;
    for (i, &v) in vals.iter().enumerate() {
        if v > best_v {
            best_v = v;
            best_i = Some(i);
        }
    }
    if best_v > 0.0 { best_i } else { None }
}

fn argmax_u32(vals: &[u32]) -> Option<usize> {
    let mut best_i = None;
    let mut best_v = 0u32;
    for (i, &v) in vals.iter().enumerate() {
        if v > best_v {
            best_v = v;
            best_i = Some(i);
        }
    }
    best_i
}

fn count_ring_transitions(ring: &[bool; 6]) -> u32 {
    let mut t = 0u32;
    for i in 0..6 {
        if ring[i] != ring[(i + 1) % 6] {
            t += 1;
        }
    }
    t
}

/// Dual-vertex integer coordinates `(qx, qy)` on a pointy-top odd-r hex grid:
/// Hex `(x, y)` center sits at `cx2 = 2*x + (y & 1)`, `cy3 = 3*y`:
///   N  = (cx2,     cy3 + 2)
///   NE = (cx2 + 1, cy3 + 1)
///   SE = (cx2 + 1, cy3 - 1)
///   S  = (cx2,     cy3 - 2)
///   SW = (cx2 - 1, cy3 - 1)
///   NW = (cx2 - 1, cy3 + 1)
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
struct DualVertex(i32, i32);

fn normalize_qx(qx: i32, w: u32, wrap_x: bool) -> i32 {
    if wrap_x {
        qx.rem_euclid((2 * w) as i32)
    } else {
        qx
    }
}

fn hex_vertices(x: u32, y: u32, w: u32, wrap_x: bool) -> [DualVertex; 6] {
    let cx2 = (2 * x + (y & 1)) as i32;
    let cy3 = (3 * y) as i32;
    [
        DualVertex(normalize_qx(cx2, w, wrap_x), cy3 + 2),     // 0: N
        DualVertex(normalize_qx(cx2 + 1, w, wrap_x), cy3 + 1), // 1: NE
        DualVertex(normalize_qx(cx2 + 1, w, wrap_x), cy3 - 1), // 2: SE
        DualVertex(normalize_qx(cx2, w, wrap_x), cy3 - 2),     // 3: S
        DualVertex(normalize_qx(cx2 - 1, w, wrap_x), cy3 - 1), // 4: SW
        DualVertex(normalize_qx(cx2 - 1, w, wrap_x), cy3 + 1), // 5: NW
    ]
}

#[derive(Debug, Clone, Copy)]
struct CanonicalEdge {
    x: u32,
    y: u32,
    edge_flag: u8,
    flow_flag: u8,
    /// True if directed edge (u -> v) matches `flow_flag` being SET.
    flow_bit_set: bool,
}

fn reroute_rivers(
    src: &Civ5Map,
    dw: u32,
    dh: u32,
    wrap_x: bool,
    dst_is_water: &[bool],
    dst_plots: &mut [PlotData],
) -> (u32, u32) {
    let sw = src.width;
    let sh = src.height;

    // 1. Extract all directed source river edges (u -> v)
    let mut src_edges: Vec<(DualVertex, DualVertex)> = Vec::new();
    for y in 0..sh {
        for x in 0..sw {
            let fl = src.plot(x, y).flags;
            if (fl & (FLAG_W_OF_RIVER | FLAG_NW_OF_RIVER | FLAG_NE_OF_RIVER)) == 0 {
                continue;
            }
            let v = hex_vertices(x, y, sw, wrap_x);
            if (fl & FLAG_W_OF_RIVER) != 0 {
                // E edge: NE (1) <-> SE (2)
                if (fl & FLAG_RIVER_FLOW_S) != 0 {
                    src_edges.push((v[1], v[2]));
                } else {
                    src_edges.push((v[2], v[1]));
                }
            }
            if (fl & FLAG_NW_OF_RIVER) != 0 {
                // SE edge: S (3) <-> SE (2)
                if (fl & FLAG_RIVER_FLOW_NE) != 0 {
                    src_edges.push((v[3], v[2]));
                } else {
                    src_edges.push((v[2], v[3]));
                }
            }
            if (fl & FLAG_NE_OF_RIVER) != 0 {
                // SW edge: S (3) <-> SW (4)
                if (fl & FLAG_RIVER_FLOW_NW) != 0 {
                    src_edges.push((v[3], v[4]));
                } else {
                    src_edges.push((v[4], v[3]));
                }
            }
        }
    }

    let src_edge_count = src_edges.len() as u32;
    if src_edges.is_empty() {
        return (0, 0);
    }

    // 2. Build destination dual-vertex adjacency graph + edge-to-canonical-plot map
    let mut adj: HashMap<DualVertex, Vec<(DualVertex, u32, CanonicalEdge)>> = HashMap::new();
    let mut all_land_vertices: HashSet<DualVertex> = HashSet::new();

    for y in 0..dh {
        for x in 0..dw {
            let v = hex_vertices(x, y, dw, wrap_x);
            let nbs = hex_neighbors(x, y, dw, dh, wrap_x);
            let cur_w = dst_is_water[(y * dw + x) as usize];

            let mut add_edge = |a: DualVertex,
                                b: DualVertex,
                                nb_opt: Option<(u32, u32)>,
                                edge_flag: u8,
                                flow_flag: u8| {
                let nb_w = nb_opt
                    .map(|(nx, ny)| dst_is_water[(ny * dw + nx) as usize])
                    .unwrap_or(true);
                // Prefer land-land (cost 10) and land-coast (cost 18); heavily penalize open water (cost 80)
                let cost = match (cur_w, nb_w) {
                    (false, false) => 10,
                    (false, true) | (true, false) => 18,
                    (true, true) => 80,
                };
                if !cur_w || !nb_w {
                    all_land_vertices.insert(a);
                    all_land_vertices.insert(b);
                }
                adj.entry(a).or_default().push((
                    b,
                    cost,
                    CanonicalEdge {
                        x,
                        y,
                        edge_flag,
                        flow_flag,
                        flow_bit_set: true,
                    },
                ));
                adj.entry(b).or_default().push((
                    a,
                    cost,
                    CanonicalEdge {
                        x,
                        y,
                        edge_flag,
                        flow_flag,
                        flow_bit_set: false,
                    },
                ));
            };

            // E edge: NE -> SE has FLOW_S set
            add_edge(v[1], v[2], nbs[0], FLAG_W_OF_RIVER, FLAG_RIVER_FLOW_S);
            // SE edge: S -> SE has FLOW_NE set
            add_edge(v[3], v[2], nbs[1], FLAG_NW_OF_RIVER, FLAG_RIVER_FLOW_NE);
            // SW edge: S -> SW has FLOW_NW set
            add_edge(v[3], v[4], nbs[2], FLAG_NE_OF_RIVER, FLAG_RIVER_FLOW_NW);
        }
    }

    // 3. Map each unique source vertex to its best destination vertex
    let x_scale = (dw as f64) / (sw as f64);
    let y_scale = (dh as f64) / (sh as f64);
    let mut mapped_vertex: HashMap<DualVertex, DualVertex> = HashMap::new();

    let map_v = |sv: DualVertex,
                 cache: &mut HashMap<DualVertex, DualVertex>,
                 adj: &HashMap<DualVertex, Vec<(DualVertex, u32, CanonicalEdge)>>,
                 land_vs: &HashSet<DualVertex>|
     -> DualVertex {
        if let Some(&dv) = cache.get(&sv) {
            return dv;
        }
        let tx = (sv.0 as f64) * x_scale;
        let ty = (sv.1 as f64) * y_scale;
        let cx = tx.round() as i32;
        let cy = ty.round() as i32;

        let mut best_v = DualVertex(normalize_qx(cx, dw, wrap_x), cy);
        let mut best_score = f64::MAX;

        for dy_off in -6..=6 {
            for dx_off in -4..=4 {
                let cand_x = normalize_qx(cx + dx_off, dw, wrap_x);
                let cand_y = cy + dy_off;
                let cand = DualVertex(cand_x, cand_y);
                if !adj.contains_key(&cand) {
                    continue;
                }
                let mut ddx = (cand_x as f64 - tx).abs();
                if wrap_x {
                    let span = (2 * dw) as f64;
                    ddx = ddx.min(span - ddx);
                }
                let ddy = (cand_y as f64 - ty) * 0.577350269;
                let mut score = ddx * ddx + ddy * ddy;
                if !land_vs.contains(&cand) {
                    score += 6.0; // bias toward land/coast vertices
                }
                if score < best_score {
                    best_score = score;
                    best_v = cand;
                }
            }
        }
        cache.insert(sv, best_v);
        best_v
    };

    // 4. Route every source directed edge (u -> v) via bounded A* on destination dual graph,
    //    enforcing a strict undirected forest via Union-Find so Civ 5's river spline builder
    //    (FUN_0062dcc0 upstream walker) can NEVER enter an infinite cycle.
    fn uf_find(parent: &mut HashMap<DualVertex, DualVertex>, mut v: DualVertex) -> DualVertex {
        let mut root = v;
        while let Some(&p) = parent.get(&root) {
            if p == root {
                break;
            }
            root = p;
        }
        while let Some(&p) = parent.get(&v) {
            if p == root {
                break;
            }
            parent.insert(v, root);
            v = p;
        }
        root
    }

    let mut uf_parent: HashMap<DualVertex, DualVertex> = HashMap::new();
    let mut stamped_edges: HashSet<(u32, u32, u8)> = HashSet::new();
    for (su, sv) in src_edges {
        let du = map_v(su, &mut mapped_vertex, &adj, &all_land_vertices);
        let dv = map_v(sv, &mut mapped_vertex, &adj, &all_land_vertices);
        if du == dv {
            continue;
        }
        if let Some(path_edges) = shortest_dual_path(du, dv, dw, wrap_x, &adj) {
            for (ea, eb, ce) in path_edges {
                let idx = (ce.y * dw + ce.x) as usize;
                // Do not draw river segments completely inside open water (both sides water)
                let nb_idx = match ce.edge_flag {
                    FLAG_W_OF_RIVER => hex_neighbors(ce.x, ce.y, dw, dh, wrap_x)[0],
                    FLAG_NW_OF_RIVER => hex_neighbors(ce.x, ce.y, dw, dh, wrap_x)[1],
                    _ => hex_neighbors(ce.x, ce.y, dw, dh, wrap_x)[2],
                };
                let cur_w = dst_is_water[idx];
                let nb_w = nb_idx
                    .map(|(nx, ny)| dst_is_water[(ny * dw + nx) as usize])
                    .unwrap_or(true);
                if cur_w && nb_w {
                    continue;
                }

                if stamped_edges.contains(&(ce.x, ce.y, ce.edge_flag)) {
                    continue;
                }
                let ra = uf_find(&mut uf_parent, ea);
                let rb = uf_find(&mut uf_parent, eb);
                if ra == rb {
                    // Would close a river cycle — drop this edge to keep the river network a DAG/forest!
                    continue;
                }
                uf_parent.insert(ra, rb);
                stamped_edges.insert((ce.x, ce.y, ce.edge_flag));
                dst_plots[idx].flags |= ce.edge_flag;
                if ce.flow_bit_set {
                    dst_plots[idx].flags |= ce.flow_flag;
                } else {
                    dst_plots[idx].flags &= !ce.flow_flag;
                }
            }
        }
    }

    (src_edge_count, stamped_edges.len() as u32)
}

#[derive(Copy, Clone, Eq, PartialEq)]
struct AStarNode {
    f: u32,
    g: u32,
    v: DualVertex,
}

impl Ord for AStarNode {
    fn cmp(&self, other: &Self) -> Ordering {
        other.f.cmp(&self.f).then_with(|| other.g.cmp(&self.g))
    }
}

impl PartialOrd for AStarNode {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

fn dual_heuristic(a: DualVertex, b: DualVertex, dw: u32, wrap_x: bool) -> u32 {
    let mut dx = (a.0 - b.0).abs();
    if wrap_x {
        let span = (2 * dw) as i32;
        dx = dx.min(span - dx);
    }
    let dy = (a.1 - b.1).abs();
    ((dx + dy / 2) as u32) * 8
}

fn shortest_dual_path(
    start: DualVertex,
    goal: DualVertex,
    dw: u32,
    wrap_x: bool,
    adj: &HashMap<DualVertex, Vec<(DualVertex, u32, CanonicalEdge)>>,
) -> Option<Vec<(DualVertex, DualVertex, CanonicalEdge)>> {
    let mut open = BinaryHeap::new();
    let mut best_g: HashMap<DualVertex, u32> = HashMap::new();
    let mut came_from: HashMap<DualVertex, (DualVertex, CanonicalEdge)> = HashMap::new();

    best_g.insert(start, 0);
    open.push(AStarNode {
        f: dual_heuristic(start, goal, dw, wrap_x),
        g: 0,
        v: start,
    });

    let mut expansions = 0u32;
    while let Some(cur) = open.pop() {
        if cur.v == goal {
            let mut edges = Vec::new();
            let mut node = goal;
            while node != start {
                let (prev, ce) = came_from[&node];
                edges.push((prev, node, ce));
                node = prev;
            }
            edges.reverse();
            return Some(edges);
        }
        expansions += 1;
        if expansions > 512 {
            break;
        }
        if cur.g > *best_g.get(&cur.v).unwrap_or(&u32::MAX) {
            continue;
        }
        if let Some(nbs) = adj.get(&cur.v) {
            for &(next_v, cost, ce) in nbs {
                let ng = cur.g + cost;
                if ng < *best_g.get(&next_v).unwrap_or(&u32::MAX) {
                    best_g.insert(next_v, ng);
                    came_from.insert(next_v, (cur.v, ce));
                    open.push(AStarNode {
                        f: ng + dual_heuristic(next_v, goal, dw, wrap_x),
                        g: ng,
                        v: next_v,
                    });
                }
            }
        }
    }
    None
}

fn plot_touches_river(
    plots: &[PlotData],
    x: u32,
    y: u32,
    w: u32,
    h: u32,
    wrap_x: bool,
) -> bool {
    let fl = plots[(y * w + x) as usize].flags;
    if (fl & (FLAG_W_OF_RIVER | FLAG_NW_OF_RIVER | FLAG_NE_OF_RIVER)) != 0 {
        return true;
    }
    let nbs = hex_neighbors(x, y, w, h, wrap_x);
    // W neighbor's E edge (W_OF_RIVER)
    if let Some((nx, ny)) = nbs[3] {
        if (plots[(ny * w + nx) as usize].flags & FLAG_W_OF_RIVER) != 0 {
            return true;
        }
    }
    // NW neighbor's SE edge (NW_OF_RIVER)
    if let Some((nx, ny)) = nbs[4] {
        if (plots[(ny * w + nx) as usize].flags & FLAG_NW_OF_RIVER) != 0 {
            return true;
        }
    }
    // NE neighbor's SW edge (NE_OF_RIVER)
    if let Some((nx, ny)) = nbs[5] {
        if (plots[(ny * w + nx) as usize].flags & FLAG_NE_OF_RIVER) != 0 {
            return true;
        }
    }
    false
}

fn transfer_natural_wonders(
    src: &Civ5Map,
    dw: u32,
    dh: u32,
    wrap_x: bool,
    dst_is_water: &[bool],
    dst_plots: &mut [PlotData],
) -> (u32, u32) {
    let sw = src.width;
    let sh = src.height;
    let mut by_wonder: HashMap<u8, Vec<(u32, u32, bool)>> = HashMap::new();
    let mut src_count = 0u32;

    for y in 0..sh {
        for x in 0..sw {
            let nw = src.plot(x, y).natural_wonder;
            if nw != INVALID_U8 {
                src_count += 1;
                let water = src.is_water_terrain(src.plot(x, y).terrain);
                by_wonder.entry(nw).or_default().push((x, y, water));
            }
        }
    }

    let mut dst_count = 0u32;
    let x_scale = dw as f64 / sw as f64;
    let y_scale = dh as f64 / sh as f64;

    for (nw, coords) in by_wonder {
        // Great Barrier Reef has 2 adjacent tiles in Civ 5; preserve each distinct source tile
        for (sx, sy, want_water) in coords {
            let tx = ((sx as f64 + 0.5) * x_scale).round() as i32;
            let ty = ((sy as f64 + 0.5) * y_scale).round().clamp(1.0, (dh - 2) as f64) as i32;
            if let Some((bx, by)) =
                find_nearest_plot(tx, ty, dw, dh, wrap_x, 8, |x, y| {
                    let i = (y * dw + x) as usize;
                    dst_is_water[i] == want_water && dst_plots[i].natural_wonder == INVALID_U8
                })
            {
                let i = (by * dw + bx) as usize;
                dst_plots[i].natural_wonder = nw;
                dst_plots[i].feature = INVALID_U8;
                if !want_water {
                    // Most land natural wonders sit on mountain/flat tile cleanly
                    let wonder_name = src
                        .natural_wonders
                        .get(nw as usize)
                        .map(|s| s.as_str())
                        .unwrap_or("");
                    if wonder_name.contains("FUJI")
                        || wonder_name.contains("VOLCANO")
                        || wonder_name.contains("POTOSI")
                        || wonder_name.contains("SINAI")
                        || wonder_name.contains("KAILASH")
                        || wonder_name.contains("ULURU")
                        || wonder_name.contains("KILIMANJARO")
                        || wonder_name.contains("SRI_PADA")
                        || wonder_name.contains("MESA")
                        || wonder_name.contains("GIBRALTAR")
                    {
                        dst_plots[i].elevation = ELEV_MOUNTAINS;
                    }
                }
                dst_count += 1;
            }
        }
    }
    (src_count, dst_count)
}

fn redistribute_resources(
    src: &Civ5Map,
    dw: u32,
    dh: u32,
    wrap_x: bool,
    seed: u64,
    dst_is_water: &[bool],
    dst_plots: &mut [PlotData],
) -> (u32, u32) {
    let sw = src.width;
    let sh = src.height;
    let mut deposits: Vec<(u32, u32, u8, u8, bool)> = Vec::new();
    for y in 0..sh {
        for x in 0..sw {
            let p = src.plot(x, y);
            if p.resource != INVALID_U8 {
                let water = src.is_water_terrain(p.terrain);
                deposits.push((x, y, p.resource, p.resource_amount, water));
            }
        }
    }
    let src_count = deposits.len() as u32;
    if deposits.is_empty() {
        return (0, 0);
    }

    let x_scale = dw as f64 / sw as f64;
    let y_scale = dh as f64 / sh as f64;
    let area_scale = ((dw * dh) as f64) / ((sw * sh) as f64);
    let mut dst_count = 0u32;

    // Place primary scaled deposit for every original resource, plus a balanced
    // secondary deposit when area_scale >= 1.75 (for ~60% of deposits) with >=2 hex spacing.
    for (idx, (sx, sy, res, amt, want_water)) in deposits.into_iter().enumerate() {
        let copies = if area_scale >= 1.75 && (det_hash(seed, sx, sy ^ idx as u32) % 10) < 6 {
            2
        } else {
            1
        };

        for copy in 0..copies {
            let jitter_x = if copy == 0 {
                0.0
            } else {
                let h = det_hash(seed.wrapping_add(copy as u64), sx, sy);
                ((h % 5) as f64) - 2.0
            };
            let jitter_y = if copy == 0 {
                0.0
            } else {
                let h = det_hash(seed.wrapping_add(copy as u64 + 77), sy, sx);
                ((h % 5) as f64) - 2.0
            };
            let tx = ((sx as f64 + 0.5) * x_scale + jitter_x).round() as i32;
            let ty = ((sy as f64 + 0.5) * y_scale + jitter_y)
                .round()
                .clamp(1.0, (dh - 2) as f64) as i32;

            if let Some((bx, by)) = find_nearest_plot(tx, ty, dw, dh, wrap_x, 6, |x, y| {
                let i = (y * dw + x) as usize;
                let p = dst_plots[i];
                if dst_is_water[i] != want_water
                    || p.resource != INVALID_U8
                    || p.natural_wonder != INVALID_U8
                    || p.elevation == ELEV_MOUNTAINS
                {
                    return false;
                }
                // Avoid adjacent duplicate resources
                !hex_neighbors(x, y, dw, dh, wrap_x).iter().flatten().any(|&(nx, ny)| {
                    dst_plots[(ny * dw + nx) as usize].resource == res
                })
            }) {
                let i = (by * dw + bx) as usize;
                dst_plots[i].resource = res;
                dst_plots[i].resource_amount = amt;
                dst_count += 1;
            }
        }
    }

    (src_count, dst_count)
}

fn place_scaled_starts(
    src: &Civ5Map,
    dw: u32,
    dh: u32,
    wrap_x: bool,
    tsl_entries: &[RawTslEntry],
    dst_is_water: &[bool],
    dst_plots: &mut [PlotData],
) -> (u32, u32, Vec<TslEntry>) {
    let sw = src.width;
    let sh = src.height;
    let x_scale = dw as f64 / sw as f64;
    let y_scale = dh as f64 / sh as f64;
    let ice_f = src.feature_index("FEATURE_ICE");

    let mut occupied: Vec<(u32, u32)> = Vec::new();
    let mut major_count = 0u32;
    let mut minor_count = 0u32;
    let mut scaled_tsl = Vec::new();

    let mut place_one = |sx: u32,
                         sy: u32,
                         is_minor: bool,
                         min_sep: f64,
                         dst_plots: &mut [PlotData]|
     -> Option<(u32, u32)> {
        let tx = ((sx as f64 + 0.5) * x_scale).round() as i32;
        let ty = ((sy as f64 + 0.5) * y_scale)
            .round()
            .clamp(2.0, (dh - 3) as f64) as i32;

        // First try with preferred separation, then relax to 2.0 hexes if crowded (e.g., Europe)
        for sep in [min_sep, 2.5, 1.5] {
            if let Some((bx, by)) = find_nearest_plot(tx, ty, dw, dh, wrap_x, 12, |x, y| {
                let i = (y * dw + x) as usize;
                let p = dst_plots[i];
                if dst_is_water[i]
                    || p.elevation == ELEV_MOUNTAINS
                    || p.natural_wonder != INVALID_U8
                    || (ice_f.is_some() && Some(p.feature) == ice_f)
                    || (p.flags & (FLAG_START_POS_MAJOR | FLAG_START_POS_MINOR)) != 0
                {
                    return false;
                }
                occupied
                    .iter()
                    .all(|&(ox, oy)| hex_dist_wrapped(x, y, ox, oy, dw, wrap_x) >= sep)
            }) {
                let i = (by * dw + bx) as usize;
                dst_plots[i].flags |= if is_minor {
                    FLAG_START_POS_MINOR
                } else {
                    FLAG_START_POS_MAJOR
                };
                occupied.push((bx, by));
                return Some((bx, by));
            }
        }
        None
    };

    // 1. Scale any embedded START_POS_MAJOR / START_POS_MINOR flags from input map
    for y in 0..sh {
        for x in 0..sw {
            let fl = src.plot(x, y).flags;
            if (fl & FLAG_START_POS_MAJOR) != 0 {
                if place_one(x, y, false, 4.0, dst_plots).is_some() {
                    major_count += 1;
                }
            } else if (fl & FLAG_START_POS_MINOR) != 0 {
                if place_one(x, y, true, 3.0, dst_plots).is_some() {
                    minor_count += 1;
                }
            }
        }
    }

    // 2. Scale external TSL entries (e.g., YnAEMP XML), deduplicating by civ_type
    let mut seen_civs: HashSet<String> = HashSet::new();
    for entry in tsl_entries {
        if entry.x >= sw || entry.y >= sh || !seen_civs.insert(entry.civ_type.clone()) {
            continue;
        }
        let min_sep = if entry.is_minor { 3.0 } else { 4.0 };
        if let Some((bx, by)) = place_one(entry.x, entry.y, entry.is_minor, min_sep, dst_plots) {
            if entry.is_minor {
                minor_count += 1;
            } else {
                major_count += 1;
            }
            scaled_tsl.push(TslEntry {
                civ_type: entry.civ_type.clone(),
                is_minor: entry.is_minor,
                src_x: entry.x,
                src_y: entry.y,
                dst_x: bx,
                dst_y: by,
            });
        }
    }

    (major_count, minor_count, scaled_tsl)
}

fn find_nearest_plot<F>(
    tx: i32,
    ty: i32,
    w: u32,
    h: u32,
    wrap_x: bool,
    max_radius: i32,
    pred: F,
) -> Option<(u32, u32)>
where
    F: Fn(u32, u32) -> bool,
{
    let mut best: Option<((u32, u32), f64)> = None;
    for r in 0..=max_radius {
        for dy in -r..=r {
            let ny = ty + dy;
            if ny < 0 || ny >= h as i32 {
                continue;
            }
            for dx in -r..=r {
                if dx.abs().max(dy.abs()) != r {
                    continue;
                }
                let nx = if wrap_x {
                    (tx + dx).rem_euclid(w as i32) as u32
                } else {
                    let raw = tx + dx;
                    if raw < 0 || raw >= w as i32 {
                        continue;
                    }
                    raw as u32
                };
                let ny_u = ny as u32;
                if !pred(nx, ny_u) {
                    continue;
                }
                let dist = ((dx as f64) * (dx as f64) + (dy as f64) * (dy as f64)).sqrt();
                if best.map(|(_, bd)| dist < bd).unwrap_or(true) {
                    best = Some(((nx, ny_u), dist));
                }
            }
        }
        if best.is_some() {
            return best.map(|(p, _)| p);
        }
    }
    None
}

#[cfg(test)]
mod tests {
    use super::*;

    fn make_synthetic_map(w: u32, h: u32) -> Civ5Map {
        let mut plots = vec![
            PlotData {
                terrain: 6, // OCEAN
                ..PlotData::default()
            };
            (w * h) as usize
        ];
        // Island in center
        for y in 4..(h - 4) {
            for x in 4..(w - 4) {
                let i = (y * w + x) as usize;
                plots[i].terrain = 0; // GRASS
                if x == w / 2 && y == h / 2 {
                    plots[i].elevation = ELEV_MOUNTAINS;
                }
                if x == w / 2 - 2 && y >= 5 && y <= h - 6 {
                    plots[i].flags |= FLAG_W_OF_RIVER | FLAG_RIVER_FLOW_S;
                }
            }
        }
        // Place one resource, one natural wonder, and one major start
        let mid = ((h / 2) * w + (w / 2 + 2)) as usize;
        plots[mid].resource = 0;
        plots[mid].resource_amount = 4;
        let nw_i = ((h / 2 - 1) * w + (w / 2 - 1)) as usize;
        plots[nw_i].natural_wonder = 0;
        let st_i = ((h / 2 + 1) * w + (w / 2 + 1)) as usize;
        plots[st_i].flags |= FLAG_START_POS_MAJOR;

        Civ5Map {
            version: 12,
            has_scenario: false,
            width: w,
            height: h,
            players: 0,
            settings: SETTING_WORLD_WRAP_X,
            terrains: vec![
                "TERRAIN_GRASS".into(),
                "TERRAIN_PLAINS".into(),
                "TERRAIN_DESERT".into(),
                "TERRAIN_TUNDRA".into(),
                "TERRAIN_SNOW".into(),
                "TERRAIN_COAST".into(),
                "TERRAIN_OCEAN".into(),
            ],
            features: vec!["FEATURE_ICE".into(), "FEATURE_FOREST".into()],
            natural_wonders: vec!["FEATURE_CRATER".into()],
            resources: vec!["RESOURCE_IRON".into()],
            mod_data: Vec::new(),
            map_name: "Test Map".into(),
            description: "Synthetic unit test map".into(),
            world_size: Vec::new(),
            plots,
            scenario_preamble: Vec::new(),
        }
    }

    #[test]
    fn roundtrip_and_upscale_preserve_rivers_wonders_and_starts() {
        let src = make_synthetic_map(24, 16);
        let bytes = src.to_bytes();
        let reparsed = Civ5Map::from_bytes(&bytes).expect("roundtrip parse");
        assert_eq!(reparsed.width, 24);
        assert_eq!(reparsed.height, 16);
        assert_eq!(reparsed.plots.len(), 24 * 16);

        let opts = ScaleOptions {
            target_width: 34,
            target_height: 22,
            smooth_passes: 2,
            preserve_chokepoints: true,
            map_name: None,
            description: None,
            seed: 42,
            tsl_entries: vec![],
        };
        let (dst, rep) = scale_map(&reparsed, &opts).expect("scale map");
        assert_eq!(dst.width, 34);
        assert_eq!(dst.height, 22);
        assert!(rep.dst_river_edges >= rep.src_river_edges, "rivers should stay continuous when upscaled");
        assert_eq!(rep.dst_wonders, 1, "natural wonder must be placed exactly once");
        assert_eq!(rep.major_starts_placed, 1, "major start must be preserved");
        assert!(rep.dst_resources >= 1, "resources should be redistributed");

        // Ensure output bytes also roundtrip cleanly
        let out_bytes = dst.to_bytes();
        let out_parsed = Civ5Map::from_bytes(&out_bytes).expect("output roundtrip");
        assert_eq!(out_parsed.width, 34);
        assert_eq!(out_parsed.height, 22);
    }

    #[test]
    fn ynaemp_tsl_xml_parses_rows() {
        let xml = r#"
        <GameData>
          <Civilizations_YagemStartPosition>
            <Row>
              <Type>CIVILIZATION_ROME</Type>
              <X>21</X>
              <Y>58</Y>
            </Row>
            <Row>
              <Type>CIVILIZATION_EGYPT</Type>
              <X>32</X>
              <Y>43</Y>
            </Row>
          </Civilizations_YagemStartPosition>
        </GameData>"#;
        let rows = parse_ynaemp_tsl_xml(xml, "YagemStartPosition", false);
        assert_eq!(rows.len(), 2);
        assert_eq!(rows[0].civ_type, "CIVILIZATION_ROME");
        assert_eq!((rows[0].x, rows[0].y), (21, 58));
    }
}
