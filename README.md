# Smoke Detector System

## About
An automated smoke detection system that triggers an audible alarm 
when smoke levels exceed a safe threshold, enhancing fire safety.

## Components Used
- MQ-2 Gas/Smoke Sensor
- Arduino Uno
- Buzzer
- LED indicator
- Resistors, jumper wires, breadboard

## How It Works
1. MQ-2 sensor continuously monitors air for smoke/gas particles
2. When smoke level crosses the threshold, Arduino reads the signal
3. Buzzer triggers an alarm within 3 seconds of detection
4. LED indicator lights up as a visual alert

## Results
- False alarm rate below 5% after calibration across 20+ test runs
- Response time under 3 seconds from detection to alarm

## Tools
- Arduino IDE
- Proteus (circuit simulation)
- C/C++
