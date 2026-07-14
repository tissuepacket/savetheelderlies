#include "HeartRateSensor.h"

#include <iostream>

int main() {
    HeartRateSensor sensor(120);

    sensor.onThresholdExceeded([](int currentHeartRate, int thresholdHeartRate) {
        std::cout << "ALERT: heart rate " << currentHeartRate
                  << " exceeded threshold " << thresholdHeartRate << '\n';
        std::cout << "Forward this signal to the ambulance-calling module.\n";
    });

    const int sampleReadings[] = {72, 88, 117, 126};

    for (int reading : sampleReadings) {
        sensor.ingestReading(reading);
    }

    return 0;
}