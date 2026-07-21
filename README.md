# Automatic Waste Segregation System Using Arduino

An Arduino Uno–based prototype that detects and separates **dry, wet, and metallic waste**. The system uses an IR sensor for object detection, a moisture sensor for wet/dry classification, and a proximity sensor for metal detection. A servo opens the inlet while a stepper motor aligns the appropriate collection bin.

![Prototype](media/prototype-front-view.png)

## Features

- Detects the presence of waste using an IR sensor
- Uses moisture readings to distinguish wet and dry waste
- Detects metallic waste using a proximity sensor
- Rotates a three-bin platform using a stepper motor
- Opens and closes the inlet using a servo motor
- Uses red, yellow, and green LEDs as category indicators
- Provides buzzer and Serial Monitor feedback

## Intended Working Flow

1. Waste is placed near the detection section.
2. The metal sensor checks the item for metallic content.
3. If the item is not metallic, the moisture sensor checks whether it is wet.
4. If it is neither metallic nor wet, the system categorizes it as dry waste.
5. The stepper motor aligns the corresponding bin under the inlet.
6. The servo motor opens the inlet for disposal and then closes it.
7. The system returns the bin platform to its starting position and resumes standby operation.

## Hardware

- Arduino Uno
- IR obstacle/object-detection sensor
- Inductive proximity sensor for metal detection
- Rain/moisture sensor module
- Servo motor
- Stepper motor and a compatible driver board
- Active or passive buzzer
- Red, yellow, and green LEDs
- Current-limiting resistors
- Breadboard and jumper wires
- Suitable power supply
- Three-bin rotating platform

## Pin Connections

| Part | Arduino pin |
|---|---:|
| Red LED | D2 |
| Yellow LED | D3 |
| Green LED | D4 |
| IR sensor | D5 |
| Proximity sensor | D6 |
| Servo signal | D7 |
| Stepper input 1 | D8 |
| Stepper input 2 | D9 |
| Stepper input 3 | D10 |
| Stepper input 4 | D11 |
| Buzzer | D12 |
| Moisture sensor analog output | A0 |

## Images

### Circuit diagram

![Circuit diagram](media/circuit-diagram.png)

### System block diagram

![System block diagram](media/system-block-diagram.png)

### Prototype views

![Prototype top view](media/prototype-top-view.png)

## Software Requirements

- Arduino IDE
- Arduino AVR Boards package
- `Servo` library (normally included with the Arduino IDE)
- `CheapStepper` library

Install `CheapStepper` from **Tools → Manage Libraries** in the Arduino IDE, then search for `CheapStepper`.

## Uploading the Firmware

1. Open `firmware/automatic_waste_segregation/automatic_waste_segregation.ino` in the Arduino IDE.
2. Install the required libraries.
3. Select **Arduino Uno** from the board menu.
4. Select the correct serial port.
5. Verify the sketch and upload it.
6. Open Serial Monitor at **9600 baud** to view sensor readings and classifications.

## Calibration

The sketch uses a moisture threshold of `500`:

```cpp
if (rainValue < 500)
```

Sensor readings vary with the module, supply voltage, probe condition, and material. Observe dry and wet samples in Serial Monitor and adjust the threshold for your build. Confirm whether lower readings indicate wetter material on your particular sensor.

## Important Implementation Note

This repository preserves the submitted working sketch. In that sketch, the IR wet/dry routine runs first and the metal sensor is checked afterward in a separate `if` statement. If both sensors are active during one loop, the system can perform two sorting actions. The written project flow instead describes metal detection as the first-priority classification.

For a future revision, use one mutually exclusive decision chain—metal first, then wet, then dry—and wait for the object to be removed before accepting another item. This will prevent repeated or double classification. The stepper motor also has no position sensor, so its starting platform alignment must be set manually before power-up.

## Safety Notes

- Do not power a stepper motor directly from Arduino I/O pins; use the correct driver board.
- Use a separate suitable motor supply when required, with a common ground between the driver and Arduino.
- Verify that the proximity sensor output voltage is safe for the Arduino input.
- Keep exposed electronics away from wet waste and moisture.
- Test with low-voltage prototype hardware only.

## Repository Structure

```text
automatic-waste-segregation-arduino/
├── firmware/
│   └── automatic_waste_segregation/
│       └── automatic_waste_segregation.ino
├── media/
│   ├── circuit-diagram.png
│   ├── prototype-front-view.png
│   ├── prototype-top-view.png
│   └── system-block-diagram.png
├── LICENSE
└── README.md
```
## Author

**Akhil Panthangi**

## License

This project is available under the [MIT License](LICENSE).
