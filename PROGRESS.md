# PROGRESS

**Done:** Phase 1 audit; v0.1.0 repo (profiler only).
**Evidence/tests:** SDK is 5.11.2 with GD 2.2081 for Android. Bindings (`geode-sdk/bindings` main, 37df492) declare `GJBaseGameLayer`, `PlayLayer` as android-linked. Android64 lib exports `_ZN15GJBaseGameLayer6updateEf` and `_ZN9PlayLayer6onQuitEv`. `tests/frame_stats_test.cpp` passes on host g++. Not compiled against Geode (no NDK in sandbox).
**Files changed:** all files are new.
**Blockers/risks:** unverified build; Launcher 1.8.0 not checked; bindings unpinned.
**Next single action:** run the GitHub Action, test the `.geode` on the A22, send the `[Equalium]` log lines from GRIEF.
