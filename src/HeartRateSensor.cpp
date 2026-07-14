#include "HeartRateSensor.h"

#include <utility>

HeartRateSensor::HeartRateSensor(int thresholdHeartRate,
                                                                 int beatDetectionThreshold,
                                                                 std::uint64_t minimumBeatSpacingMs)
        : thresholdHeartRate_(thresholdHeartRate),
            beatDetectionThreshold_(beatDetectionThreshold),
            minimumBeatSpacingMs_(minimumBeatSpacingMs),
            pulseHigh_(false),
            lastBeatTimestampMs_(0),
            lastBpm_(0),
            lastRawSignal_(0) {}

void HeartRateSensor::setThreshold(int thresholdHeartRate) {
    thresholdHeartRate_ = thresholdHeartRate;
}

int HeartRateSensor::getThreshold() const {
    return thresholdHeartRate_;
}

void HeartRateSensor::attachHardware(RawSignalProvider rawSignalProvider, TimeProvider timeProvider) {
    rawSignalProvider_ = std::move(rawSignalProvider);
    timeProvider_ = std::move(timeProvider);
}

void HeartRateSensor::onBpmComputed(BpmSignal signalHandler) {
    bpmSignal_ = std::move(signalHandler);
}

void HeartRateSensor::onThresholdExceeded(ThresholdSignal signalHandler) {
    signalHandler_ = std::move(signalHandler);
}

bool HeartRateSensor::poll() {
    if (!rawSignalProvider_ || !timeProvider_) {
        return false;
    }

    lastRawSignal_ = rawSignalProvider_();
    const std::uint64_t nowMs = timeProvider_();

    if (lastRawSignal_ > beatDetectionThreshold_) {
        if (!pulseHigh_ && (lastBeatTimestampMs_ == 0 ||
                            nowMs - lastBeatTimestampMs_ >= minimumBeatSpacingMs_)) {
            if (lastBeatTimestampMs_ != 0) {
                const std::uint64_t intervalMs = nowMs - lastBeatTimestampMs_;
                if (intervalMs > 0) {
                    lastBpm_ = static_cast<int>(60000 / intervalMs);
                    if (bpmSignal_) {
                        bpmSignal_(lastBpm_);
                    }
                    if (lastBpm_ > thresholdHeartRate_ && signalHandler_) {
                        signalHandler_(lastBpm_, thresholdHeartRate_);
                    }
                }
            }

            lastBeatTimestampMs_ = nowMs;
            pulseHigh_ = true;
            return true;
        }
    } else {
        pulseHigh_ = false;
    }

    return false;
}

int HeartRateSensor::getLastBpm() const {
    return lastBpm_;
}

int HeartRateSensor::getLastRawSignal() const {
    return lastRawSignal_;
}