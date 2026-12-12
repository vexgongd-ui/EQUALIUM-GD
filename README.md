# Equalium GD

Performance mod for Geometry Dash on Android, built with Geode. Goal: fewer frame-time spikes in heavy levels without changing gameplay.

**Status: v0.1.0, profiler only.** No optimizations yet. It adds no gameplay or rendering changes; it only measures.

## Verified compatibility
- Geode 5.11.2, Geometry Dash 2.2081 (from the Geode 5.11.2 source's `CMakeLists.txt`).
- Android32 and Android64 are built into one `.geode`.
- Hooked: `GJBaseGameLayer::update(float)` and `PlayLayer::onQuit()`. Both exist in the `geode-sdk/bindings` 2.2081 files and in the Android64 `libcocos2dcpp.so` exports.
- **Not verified:** compilation by the author, Android Launcher 1.8.0 behavior, on-device results.

## Build (GitHub Actions)
1. Create a GitHub repo and upload all files from this folder (keep `.github/workflows/build.yml`).
2. Open the **Actions** tab, pick **Build Equalium GD (Android)**, press **Run workflow**.
3. When it finishes, open the run and download **Build Output** under Artifacts. Unzip it to get `foxy.equalium-gd.geode`.
4. Copy the `.geode` file into the Geode mods folder on the phone (Geode Launcher: Mods menu / open mods folder), then restart GD.

The workflow uses `geode-sdk/bindings` at `main`, so a future bindings change could break the build.

## Usage
Play a level; every ~10 s and on level exit the Geode log gets one `[Equalium]` line: avg FPS, 1% low, max frame, spikes (>25 ms) and update cost. Use `docs/BENCHMARK_TEMPLATE.md` to record runs. Turn it off in the mod settings (**Frame-time profiler**).

## Limits
- "Update ms" is CPU time in `GJBaseGameLayer::update`; it is a proxy, not GPU time.
- Pauses and loading gaps over 250 ms are dropped from samples.
- No license chosen yet. Add one before publishing.
- Geode's `AGENTS.md` says AI-written mods are not allowed on the Geode index. Sideloading is unaffected.

## Tests
`g++ -std=c++20 -Wall -Wextra -I src tests/frame_stats_test.cpp && ./a.out` checks the statistics code on a PC. The hooks themselves are untested.
