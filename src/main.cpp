#include "HeartRateResponder.h"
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
    HeartRateResponder responder;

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

    responder.onEmergency([](int bpm) {
        std::cout << "EMERGENCY SIGNAL: forward BPM " << bpm
                  << " to the ambulance-calling module.\n";
    });

    sensor.onThresholdExceeded([](int currentHeartRate, int thresholdHeartRate) {
        std::cout << "ALERT: detected BPM " << currentHeartRate
                  << " exceeded threshold " << thresholdHeartRate << '\n';
    });

    sensor.onBpmComputed([&](int bpm) {
        std::cout << "Raw signal: " << sensor.getLastRawSignal()
                  << ", BPM: " << bpm << '\n';
        responder.respond(bpm);
    });

    for (std::size_t i = 0; i < rawSignalSamples.size(); ++i) {
        sensor.poll();
    }

    return 0;
}