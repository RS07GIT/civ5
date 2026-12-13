# Civ5TurboNet Late-Game Performance & Profiling Guide

Late-game Civ 5 turn times on Large/Huge maps with many AI players are dominated by a handful of algorithmic hotspots in `CvGameCore_Expansion2.dll` plus 32-bit memory fragmentation.

## Optimizations Implemented

### 1. O(log N) Binary Min-Heap A* Pathfinder (`gamecore/overlays/CvAStar.cpp`)
- **Vanilla bottleneck**: `CvAStar::AddToOpen` and `CvAStar::UpdateOpenNode` used a sorted doubly-linked list with O(N) linear traversal on every newly explored tile. On Large/Huge late-game maps with hundreds of units, open sets grow large and pathfinding degrades toward O(N²) pointer chasing.
- **Optimization**: Replaced `m_pOpen` with a contiguous `std::vector<CvAStarNode*> m_vOpenHeap` binary min-heap (pre-reserved to 1024 entries) with an intrusive `m_iHeapIndex` on `CvAStarNode` for O(log N) `AddToOpen`, `GetBest`, and `UpdateOpenNode`, plus monotonic `m_uiOpenOrder` tie-breaking to guarantee 100% deterministic multiplayer path selection.

### 2. Cached Citadel List & Fast-Path `CvDangerPlots::UpdateDanger` (`gamecore/overlays/CvDangerPlots.cpp`)
- **Vanilla bottleneck**:
  - Every `UpdateDanger()` call iterated across **every plot on the entire map** (10,000+ plots on Huge) searching for Citadels — even when 0 Citadels existed.
  - Every melee unit invoked `canRangeStrikeAt()` on every plot within its movement radius.
  - Zeroing `m_DangerPlots` used a scalar loop instead of `memset`.
- **Optimization**:
  - Per-turn cached Citadel plot index list (`s_vCitadelPlots`) cuts the Citadel pass from O(NumMapPlots) to O(NumCitadels).
  - Hoists `bCanRangeStrike`, unit coordinates, and city coordinates out of inner loops, eliminating wasted `canRangeStrikeAt()` calls for non-ranged units.
  - Uses `memset` for zeroing `m_DangerPlots`.

### 3. Engine Heap, Timer & 32-bit Memory Watchdog (`crates/civ5-proxy/src/modules/engine_perf.rs`)
- Enables Windows **Low-Fragmentation Heap (LFH)** on process heaps to reduce late-game 32-bit address-space fragmentation.
- Enables 1ms multimedia timer precision (`timeBeginPeriod(1)`), restored cleanly on exit.
- Monitors 32-bit virtual address usage and logs warnings before hitting the 4GB LAA OOM crash wall (`memory_warn_mb = 3100`).
- Stall watchdog alerts whenever an AI turn exceeds `stall_watchdog_ms`, recording exact turn, active player, unit count, and city count.

## Profiling Further Bottlenecks

After playing a game, run:
```powershell
.\dist\civ5-cli.exe perf-report
```
This parses the structured `.jsonl` log and ranks:
1. Average player turn duration
2. Slowest 10 turns (with player ID & Human/AI tag)
3. Top AI subsystems by cumulative CPU time (`DangerPlots`, `TacticalAnalysisMap`, `DiplomacyAI`, `CitiesDoTurn`, `UpdatePlots`, `EconomicAI`, `MilitaryAI`, `TradeAI`, `MinorCivAI`, etc.)

Use those measurements to prioritize future `gamecore/overlays/` targets (e.g., `CvTacticalAI`, `CvHomelandAI`, `CvCityCitizens`, `CvBuilderTaskingAI`, `CvTacticalAnalysisMap`).
