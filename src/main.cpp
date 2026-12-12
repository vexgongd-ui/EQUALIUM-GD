#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <atomic>
#include <chrono>

#include "FrameStats.hpp"

using namespace geode::prelude;

namespace {
    using Clock = std::chrono::steady_clock;

    std::atomic_bool g_profilerEnabled{true};
    equalium::FrameWindow g_window;          // touched only from the GD main/render thread
    Clock::time_point g_lastFrameStart{};
    bool g_hasLast = false;

    void flushWindow(char const* reason) {
        if (g_window.empty()) return;
        auto s = g_window.summarize();
        log::info(
            "[Equalium] {} | frames={} avg={:.1f} FPS ({:.2f} ms) | 1% low={:.1f} FPS (p99 {:.2f} ms){} | "
            "max={:.1f} ms | spikes>{:.0f}ms={} | update avg={:.2f} ms p99={:.2f} ms",
            reason, s.frames, s.avgFps, s.avgFrameMs, s.onePercentLowFps, s.p99FrameMs,
            s.reliable ? "" : " [low sample count]", s.maxFrameMs,
            equalium::FrameWindow::kSpikeMs, s.spikes, s.avgUpdateMs, s.p99UpdateMs
        );
        g_window.clear();
    }

    void resetProfiler() {
        g_window.clear();
        g_hasLast = false;
    }
}

$execute {
    g_profilerEnabled = Mod::get()->getSettingValue<bool>("enable-profiler");
    listenForSettingChanges<bool>("enable-profiler", [](bool value) {
        g_profilerEnabled = value;
        resetProfiler();
    });
}

// Measures (a) wall time between consecutive gameplay/editor updates = frame time,
// (b) the time spent inside the original update = CPU-side update cost.
// It does not change game behavior: the original is always called exactly once, unmodified.
class $modify(EqGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        if (!g_profilerEnabled.load(std::memory_order_relaxed)) {
            GJBaseGameLayer::update(dt);
            return;
        }

        auto start = Clock::now();
        GJBaseGameLayer::update(dt);
        auto end = Clock::now();

        if (g_hasLast) {
            double frameMs = std::chrono::duration<double, std::milli>(start - g_lastFrameStart).count();
            double updateMs = std::chrono::duration<double, std::milli>(end - start).count();
            if (!g_window.add(frameMs, updateMs)) {
                // gap (pause/loading): drop the sample, keep the window
            }
            if (g_window.full()) flushWindow("window");
        }
        g_lastFrameStart = start;
        g_hasLast = true;
    }
};

class $modify(EqPlayLayer, PlayLayer) {
    void onQuit() {
        if (g_profilerEnabled.load(std::memory_order_relaxed)) {
            flushWindow("level exit");
            resetProfiler();
        }
        PlayLayer::onQuit();
    }
};
