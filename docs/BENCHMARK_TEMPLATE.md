# Benchmark template

Fill one block per run. Keep measured data separate from hypotheses.

## Conditions (must be identical for baseline and modded runs)
- Device: Samsung Galaxy A22 (variant: ____ )
- GD 2.2081 / Geode 5.11.2 / Android Launcher 1.8.0
- Android version: ____ | Resolution / FPS cap: ____ | Battery / thermal state: ____
- Background apps closed: yes / no | Level + section: ____ | Warm-up: ____ s | Duration: ____ s

## Measured (copy lines from the Geode log: `[Equalium] ...`)
| Run | Build | Avg FPS | 1% low FPS | Max frame ms | Spikes >25 ms | Update avg ms | Update p99 ms |
|-----|-------|---------|-----------|--------------|---------------|---------------|---------------|
| 1 | original (profiler only) | | | | | | |
| 2 | | | | | | | |

## Interpretation (hypotheses, not measurements)
- If update avg is close to the frame time -> CPU/update-bound. If it is far below -> render/GPU-bound or frame pacing.

## Regressions observed
- ____
