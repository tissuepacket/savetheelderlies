#pragma once

#include <cstdint>
#include <functional>

class HeartRateSensor {
public:
    using RawSignalProvider = std::function<int()>;
    using TimeProvider = std::function<std::uint64_t()>;
    using BpmSignal = std::function<void(int currentBpm)>;
    using ThresholdSignal = std::function<void(int currentHeartRate, int thresholdHeartRate)>;

    explicit HeartRateSensor(int thresholdHeartRate,
                             int beatDetectionThreshold = 600,
                             std::uint64_t minimumBeatSpacingMs = 300);

    void setThreshold(int thresholdHeartRate);
    int getThreshold() const;

    void attachHardware(RawSignalProvider rawSignalProvider, TimeProvider timeProvider);
    void onBpmComputed(BpmSignal signalHandler);
    void onThresholdExceeded(ThresholdSignal signalHandler);

    bool poll();

    int getLastBpm() const;
    int getLastRawSignal() const;

private:
    RawSignalProvider rawSignalProvider_;
    TimeProvider timeProvider_;
    int thresholdHeartRate_;
    int beatDetectionThreshold_;
    std::uint64_t minimumBeatSpacingMs_;
    bool pulseHigh_;
    std::uint64_t lastBeatTimestampMs_;
    int lastBpm_;
    int lastRawSignal_;
    BpmSignal bpmSignal_;
    ThresholdSignal signalHandler_;
};