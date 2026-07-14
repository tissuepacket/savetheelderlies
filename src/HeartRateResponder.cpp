#include "HeartRateResponder.h"

#include <iostream>

HeartRateResponder::HeartRateResponder(int lowThreshold, int normalUpperThreshold, int elevatedUpperThreshold)
    : lowThreshold_(lowThreshold),
      normalUpperThreshold_(normalUpperThreshold),
      elevatedUpperThreshold_(elevatedUpperThreshold) {}

void HeartRateResponder::onEmergency(EmergencySignal signalHandler) {
    emergencySignal_ = std::move(signalHandler);
}

void HeartRateResponder::respond(int bpm) {
    if (bpm < lowThreshold_) {
        std::cout << "STATUS: LOW HEART RATE!\n";
        std::cout << "Action: Notify caregiver.\n";

        for (int i = 0; i < 2; ++i) {
            std::cout << "BUZZER: long beep 1000 Hz\n";
        }

        std::cout << "PHONE ALERT: Low heart rate detected!\n";
        return;
    }

    if (bpm <= normalUpperThreshold_) {
        std::cout << "STATUS: NORMAL\n";
        std::cout << "BUZZER: off\n";
        return;
    }

    if (bpm <= elevatedUpperThreshold_) {
        std::cout << "STATUS: ELEVATED HEART RATE\n";
        std::cout << "Action: Monitor closely.\n";

        for (int i = 0; i < 3; ++i) {
            std::cout << "BUZZER: medium beep 1500 Hz\n";
        }

        std::cout << "PHONE ALERT: Elevated heart rate.\n";
        return;
    }

    std::cout << "STATUS: HIGH HEART RATE!\n";
    std::cout << "Action: Notify caregiver immediately.\n";

    for (int i = 0; i < 5; ++i) {
        std::cout << "BUZZER: rapid beep 2000 Hz\n";
    }

    std::cout << "PHONE ALERT: High heart rate detected!\n";

    if (emergencySignal_) {
        emergencySignal_(bpm);
    }
}