#include "HeartRateSensor.h"

#include <iostream>
#include <vector>

int main() {
    const std::vector<int> rawSignalSamples = {
        480, 520, 650, 420, 470, 660, 410, 460, 670, 400, 450, 680, 390
    };

    std::uint64_t currentTimeMs = 0;
    std::size_t sampleIndex = 0;

    HeartRateSensor sensor(120, 600, 300);

    sensor.attachHardware(
        [&]() -> int {
            if (sampleIndex < rawSignalSamples.size()) {
                return rawSignalSamples[sampleIndex++];
            }
            return 400;
        },
        [&]() -> std::uint64_t {
            currentTimeMs += 150;
            return currentTimeMs;
        });

    sensor.onThresholdExceeded([](int currentHeartRate, int thresholdHeartRate) {
        std::cout << "ALERT: detected BPM " << currentHeartRate
                  << " exceeded threshold " << thresholdHeartRate << '\n';
        std::cout << "Forward this signal to the ambulance-calling module.\n";
    });

    for (std::size_t i = 0; i < rawSignalSamples.size(); ++i) {
        if (sensor.poll()) {
            std::cout << "Raw signal: " << sensor.getLastRawSignal()
                      << ", BPM: " << sensor.getLastBpm() << '\n';
        }
    }

    return 0;
}