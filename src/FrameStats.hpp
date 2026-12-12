#pragma once
// Pure C++ (no Geode/GD dependency) so it can be unit-tested on a host machine.
#include <algorithm>
#include <cstddef>
#include <vector>

namespace equalium {

struct FrameSummary {
    std::size_t frames = 0;
    double avgFrameMs = 0.0;
    double avgFps = 0.0;
    double p99FrameMs = 0.0;   // 99th-percentile frame time
    double onePercentLowFps = 0.0; // 1000 / p99FrameMs
    double maxFrameMs = 0.0;
    std::size_t spikes = 0;    // frames slower than kSpikeMs
    double avgUpdateMs = 0.0;  // mean cost of GJBaseGameLayer::update itself (CPU-side proxy)
    double p99UpdateMs = 0.0;
    bool reliable = false;     // enough samples for a meaningful 1% low
};

// Fixed-capacity window of per-frame samples. Never grows past kMaxFrames.
class FrameWindow {
public:
    static constexpr double kWindowMs = 10000.0;     // flush roughly every 10 s of gameplay
    static constexpr double kSpikeMs = 25.0;         // > 1.5x a 16.67 ms frame
    static constexpr double kGapMs = 250.0;          // longer gaps = pause/loading, discarded
    static constexpr std::size_t kMaxFrames = 2400;  // hard cap (40 s at 60 FPS)
    static constexpr std::size_t kMinReliable = 300;

    FrameWindow() {
        m_frame.reserve(kMaxFrames);
        m_update.reserve(kMaxFrames);
    }

    // Returns false if the sample was discarded as a gap.
    bool add(double frameMs, double updateMs) {
        if (frameMs > kGapMs || frameMs <= 0.0) return false;
        if (m_frame.size() >= kMaxFrames) return true; // full; wait for flush
        m_frame.push_back(static_cast<float>(frameMs));
        m_update.push_back(static_cast<float>(updateMs));
        m_elapsedMs += frameMs;
        return true;
    }

    bool full() const { return m_elapsedMs >= kWindowMs || m_frame.size() >= kMaxFrames; }
    bool empty() const { return m_frame.empty(); }
    void clear() { m_frame.clear(); m_update.clear(); m_elapsedMs = 0.0; }

    FrameSummary summarize() const {
        FrameSummary s;
        s.frames = m_frame.size();
        if (s.frames == 0) return s;
        double sumF = 0.0, sumU = 0.0;
        for (std::size_t i = 0; i < s.frames; ++i) {
            sumF += m_frame[i];
            sumU += m_update[i];
            s.maxFrameMs = std::max<double>(s.maxFrameMs, m_frame[i]);
            if (m_frame[i] > kSpikeMs) ++s.spikes;
        }
        s.avgFrameMs = sumF / s.frames;
        s.avgFps = 1000.0 / s.avgFrameMs;
        s.avgUpdateMs = sumU / s.frames;
        s.p99FrameMs = percentile99(m_frame);
        s.p99UpdateMs = percentile99(m_update);
        s.onePercentLowFps = s.p99FrameMs > 0.0 ? 1000.0 / s.p99FrameMs : 0.0;
        s.reliable = s.frames >= kMinReliable;
        return s;
    }

private:
    static double percentile99(std::vector<float> v) { // by value: sorts a copy
        std::size_t idx = static_cast<std::size_t>(0.99 * (v.size() - 1));
        std::nth_element(v.begin(), v.begin() + idx, v.end());
        return v[idx];
    }

    std::vector<float> m_frame;
    std::vector<float> m_update;
    double m_elapsedMs = 0.0;
};

} // namespace equalium
