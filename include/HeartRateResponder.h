#pragma once

#include <functional>

class HeartRateResponder {
public:
    using EmergencySignal = std::function<void(int bpm)>;

    HeartRateResponder(int lowThreshold = 50, int normalUpperThreshold = 100, int elevatedUpperThreshold = 120);

    void onEmergency(EmergencySignal signalHandler);
    void respond(int bpm);

private:
    int lowThreshold_;
    int normalUpperThreshold_;
    int elevatedUpperThreshold_;
    EmergencySignal emergencySignal_;
};