# savetheelderlies
sch project

This repo now includes a small C++ heart-rate sensor module.

Behavior:
- Accepts heart-rate readings
- Compares each reading against a configurable threshold
- Fires a callback when the threshold is exceeded so another module can trigger the ambulance flow later

Build:
```bash
cmake -S . -B build
cmake --build build
./build/savetheelderlies
```
