// Host-side check of the pure statistics code. Build: g++ -std=c++20 -Wall -Wextra -I src tests/frame_stats_test.cpp
#include <cassert>
#include <cmath>
#include <cstdio>
#include "FrameStats.hpp"
using equalium::FrameWindow;

int main() {
    // 1) steady 60 FPS
    FrameWindow w;
    for (int i = 0; i < 600; ++i) assert(w.add(1000.0 / 60.0, 4.0));
    auto s = w.summarize();
    assert(s.frames == 600 && s.reliable);
    assert(std::fabs(s.avgFps - 60.0) < 0.01);
    assert(std::fabs(s.onePercentLowFps - 60.0) < 0.01);
    assert(s.spikes == 0 && std::fabs(s.avgUpdateMs - 4.0) < 1e-6);

    // 2) 1% of frames are 50 ms spikes -> 1% low drops, spikes counted
    w.clear();
    for (int i = 0; i < 1000; ++i) w.add(i % 50 == 0 ? 50.0 : 16.0, 3.0); // 2% spikes
    s = w.summarize();
    assert(s.spikes == 20);
    assert(s.onePercentLowFps < 25.0 && s.maxFrameMs == 50.0);

    // 3) gaps and bad samples are discarded
    w.clear();
    assert(!w.add(300.0, 1.0));
    assert(!w.add(0.0, 1.0));
    assert(w.empty());

    // 4) capacity is bounded, window flush condition
    w.clear();
    for (int i = 0; i < 5000; ++i) w.add(5.0, 1.0);
    assert(w.summarize().frames == FrameWindow::kMaxFrames && w.full());

    // 5) low sample count is flagged unreliable
    w.clear();
    for (int i = 0; i < 50; ++i) w.add(16.67, 2.0);
    assert(!w.summarize().reliable);

    std::puts("frame_stats_test: all checks passed");
    return 0;
}
