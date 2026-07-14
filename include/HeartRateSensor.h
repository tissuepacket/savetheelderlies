#pragma once

#include <functional>

class HeartRateSensor {
public:
    using ThresholdSignal = std::function<void(int currentHeartRate, int thresholdHeartRate)>;

    explicit HeartRateSensor(int thresholdHeartRate);

    void setThreshold(int thresholdHeartRate);
    int getThreshold() const;

    void onThresholdExceeded(ThresholdSignal signalHandler);

    void ingestReading(int heartRate);

private:
    int thresholdHeartRate_;
    ThresholdSignal signalHandler_;
};