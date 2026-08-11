# savetheelderlies
sch project

This repo now includes a small C++ heart-rate sensor module.

Behavior:
- Polls raw sensor samples and timestamps through injected hardware callbacks
- Detects beats from the raw signal and estimates BPM from beat intervals
- Publishes each computed BPM to a responder module that mirrors the low/normal/elevated/high behavior from the Arduino example
- Fires a callback when the measured BPM exceeds a configurable threshold so another module can trigger the ambulance flow later

The hardware-facing part is the two callbacks passed into `attachHardware(...)`:
- one for reading the raw analog signal from the sensor
- one for reading the current time in milliseconds

That makes it easy to connect to a real pulse sensor or to a mocked hardware layer during development.

The responder module is in [include/HeartRateResponder.h](/Users/tissuepacket/Documents/GitHub/savetheelderlies/include/HeartRateResponder.h) and [src/HeartRateResponder.cpp](/Users/tissuepacket/Documents/GitHub/savetheelderlies/src/HeartRateResponder.cpp).

Build:
```bash
cmake -S . -B build
cmake --build build
./build/savetheelderlies
```

Arduino sketch:
- Open [ElderlyHeartRateMonitor.ino](/Users/tissuepacket/Documents/GitHub/savetheelderlies/ElderlyHeartRateMonitor/ElderlyHeartRateMonitor.ino) in Arduino IDE or VS Code.
- Wire a potentiometer or knob to `A0` and the buzzer to `D8`.
- Turn the knob to simulate a heart rate. Low values beep slowly, high values beep rapidly.
