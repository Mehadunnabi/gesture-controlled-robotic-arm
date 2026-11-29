# Gesture Controlled 5-DOF Robotic Arm

A 3D-printed 5-finger robotic hand controlled wirelessly by a wearable flex-sensor glove. Built for my B.Sc. EEE Capstone project at North South University.

![Robotic hand prototype](media/robotic-arm.jpg)

## How it works

Five 2.2-inch flex sensors (SEN-10264) are mounted along the fingers of a glove, each in a 10k-ohm voltage divider feeding an ESP32. The ESP32 reads the 5 analog channels, maps each finger's calibrated ADC range to a servo angle (`10` to `180` degrees), and sends a JSON payload over Wi-Fi (`HTTP POST` to `192.168.4.1/data`) to an ESP8266 running in SoftAP mode on the arm.

The ESP8266 parses the 5 angles and drives five MG996R servos mounted in the forearm housing. Each servo pulls a fish-wire tendon routed through the 3D-printed finger joints.

## Repository structure

```text
├── firmware/
│   ├── glove_tx/glove_tx.ino   # ESP32 flex-sensor transmitter
│   └── arm_rx/arm_rx.ino       # ESP8266 SoftAP receiver & servo driver
├── hardware/                   # Block diagram, TX/RX schematics, CAD renders, BOM
└── media/                      # Build photos and demo video
```

## Hardware & pinout

| Finger | Flex Sensor (ESP32 ADC) | Calibrated ADC Range | Servo Pin (ESP8266) | Rest Angle | Full Bent |
| --- | --- | --- | --- | --- | --- |
| Thumb | GPIO 34 | 1300 - 1800 | D0 | 10 deg | 111 deg |
| Index | GPIO 35 | 1100 - 1500 | D2 | 15 deg | 118 deg |
| Middle | GPIO 32 | 750 - 1250 | D3 | 15 deg | 132 deg |
| Ring | GPIO 33 | 100 - 300 | D4 | 10 deg | 162 deg |
| Pinky | GPIO 25 | 1450 - 1670 | D5 | 10 deg | 130 deg |

Main parts:
- ESP32 DevKit (glove transmitter)
- NodeMCU / ESP8266 (arm receiver)
- 5x 2.2" flex sensors (SEN-10264) + 10k-ohm pull-down resistors
- 5x MG996R servo motors
- Dual 3.7V 18650 Li-ion cells for servo power
- 3D-printed hand/forearm + fish-wire tendons

Total prototype cost was 14,605 BDT (~$125 USD). Full BOM is in [hardware/bom.png](hardware/bom.png).

## Setup & flashing

1. **Arduino IDE boards:**
   - Install `esp32` by Espressif Systems (for `glove_tx`)
   - Install `esp8266` by ESP8266 Community (for `arm_rx`)
2. **Flash the receiver first:** Open `firmware/arm_rx/arm_rx.ino`, select your ESP8266 board, and upload. It starts an access point named `ESP8266_Server` at `192.168.4.1`.
3. **Flash the transmitter:** Open `firmware/glove_tx/glove_tx.ino`, select your ESP32 board, and upload.
4. **Serial monitor:** Set baud rate to `9600` to check Wi-Fi connection status.

## Notes & limitations

- **Per-finger calibration is mandatory:** Every flex sensor had a slightly different resistance curve once stitched onto the glove (for example, Ring read `100-300` while Thumb read `1300-1800`). If you rebuild this, print the raw `analogRead()` values first and update the `map()` bounds in `glove_tx.ino`.
- **Update rate:** `glove_tx.ino` currently has a `delay(1000)` between HTTP POSTs from early testing; reducing this (or switching to UDP/ESP-NOW) makes tracking much smoother.
- **GPIO25 on ESP32:** Pin 25 is on ADC2, which can conflict with Wi-Fi on some ESP32 revisions. Moving the 5th sensor to an ADC1 pin (like GPIO 36 or 39) is recommended for a revision.
- **Power supply:** Power the MG996R servos from the external battery rail, not the ESP8266 5V pin, and share a common ground.

## Schematics & media

- System block diagram: [hardware/system-block-diagram.jpg](hardware/system-block-diagram.jpg)
- Transmitter circuit: [hardware/tx-circuit-schematic.jpg](hardware/tx-circuit-schematic.jpg)
- Receiver circuit: [hardware/rx-circuit-schematic.jpg](hardware/rx-circuit-schematic.jpg)
- Demo clip: [media/demo.mp4](media/demo.mp4)

![Glove sensor layout](media/glove-diagram.jpg)
