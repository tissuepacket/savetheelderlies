#include "HeartRateSensor.h"

HeartRateSensor::HeartRateSensor(int thresholdHeartRate)
    : thresholdHeartRate_(thresholdHeartRate) {}

void HeartRateSensor::setThreshold(int thresholdHeartRate) {
    thresholdHeartRate_ = thresholdHeartRate;
}

int HeartRateSensor::getThreshold() const {
    return thresholdHeartRate_;
}

void HeartRateSensor::onThresholdExceeded(ThresholdSignal signalHandler) {
    signalHandler_ = std::move(signalHandler);
}

void HeartRateSensor::ingestReading(int heartRate) {
    if (heartRate > thresholdHeartRate_ && signalHandler_) {
        signalHandler_(heartRate, thresholdHeartRate_);
    }
}