#pragma once

#include <chrono>

namespace OsmosEngine {

class Time {
public:
    Time()
        : m_TimeScale(1.0f)
        , m_DeltaTime(0.0f)
        , m_UnscaledDeltaTime(0.0f)
        , m_TotalTime(0.0f)
        , m_FrameCount(0)
    {
        m_StartTime = std::chrono::high_resolution_clock::now();
        m_LastFrameTime = m_StartTime;
    }

    void Update() {
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsed = currentTime - m_LastFrameTime;

        m_UnscaledDeltaTime = elapsed.count();
        m_DeltaTime = m_UnscaledDeltaTime * m_TimeScale;
        m_TotalTime += m_DeltaTime;
        m_FrameCount++;

        m_LastFrameTime = currentTime;
    }

    // Get scaled delta time (affected by time scale)
    float GetDeltaTime() const { return m_DeltaTime; }

    // Get unscaled delta time (real time)
    float GetUnscaledDeltaTime() const { return m_UnscaledDeltaTime; }

    // Get total scaled time since start
    float GetTotalTime() const { return m_TotalTime; }

    // Get frame count
    uint64_t GetFrameCount() const { return m_FrameCount; }

    // Get FPS
    float GetFPS() const {
        return m_UnscaledDeltaTime > 0.0f ? 1.0f / m_UnscaledDeltaTime : 0.0f;
    }

    // Time scale control (for Osmos slow-motion feature)
    void SetTimeScale(float scale) {
        m_TimeScale = std::max(0.0f, scale); // Clamp to non-negative
    }

    float GetTimeScale() const { return m_TimeScale; }

    // Reset timing
    void Reset() {
        m_StartTime = std::chrono::high_resolution_clock::now();
        m_LastFrameTime = m_StartTime;
        m_TotalTime = 0.0f;
        m_FrameCount = 0;
    }

private:
    std::chrono::high_resolution_clock::time_point m_StartTime;
    std::chrono::high_resolution_clock::time_point m_LastFrameTime;

    float m_TimeScale;
    float m_DeltaTime;
    float m_UnscaledDeltaTime;
    float m_TotalTime;
    uint64_t m_FrameCount;
};

} // namespace OsmosEngine
