# Automatic Motor Protection and Cooling System

An Arduino Nano based system that protects a 5 V DC motor from abnormal voltage, high temperature and overload, and runs a cooling fan automatically.

> **Warning: this project uses 230 V AC, which can kill.** Insulate all mains joints, never touch the circuit while it is plugged in, and get help from a qualified person or your lab supervisor.
>
> The circuit diagram does not show a fuse or mains switch. Add both before building.

## Features

- Over-voltage and under-voltage protection
- Over-temperature protection with automatic restart after cooling
- Over-current (overload) protection
- Automatic cooling fan control
- 16x2 LCD showing voltage, temperature, current and status
- LED indication for each fault, with a buzzer
- TEST mode to simulate mains voltage using a potentiometer

## System Overview

![Signal flow from the three sensor inputs through the Arduino Nano to the motor, fan, indicators and display](circuit/block_diagram.png)

## Hardware

<img src="images/hardware.jpg" width="460" alt="Motor protection prototype with the LCD showing HIGH VOLTAGE and the red fault indicator lit">

The LCD shows a high-voltage trip at 279 V (simulated in TEST mode) and a motor current of 0.00 A.

## Circuit Diagram

![Circuit diagram](circuit/circuit_diagram.png)

See the [components list](components.md) for part values and quantities.

## Pin Connections

| Arduino pin | Connected to |
|---|---|
| D2 | Over-voltage LED |
| D3 | Under-voltage LED |
| D4 | Over-temperature LED |
| D5 | Over-current LED |
| D6 | Fan ON LED |
| D8 | Relay module IN |
| D9 | Cooling fan (BD139) |
| D10 | Buzzer (BC547) |
| A0 | Mains voltage sensing / test knob |
| A1 | NTC temperature sensor |
| A2 | Motor current sensing |
| A4 | LCD SDA |
| A5 | LCD SCL |

**Power:** Regulator 1 gives +5 V Load (motor, fan, relay, buzzer). Regulator 2 gives +5 V Control (Arduino, LCD, sensors). Both share a common ground.

## Protection Limits

| Condition | Action | Recovery |
|---|---|---|
| Voltage above 250 V | Motor OFF | Automatic, below 245 V |
| Voltage below 200 V | Motor OFF | Automatic, above 205 V |
| Temperature 45 °C or more | Fan ON | Fan OFF at 43 °C or less |
| Temperature 65 °C or more | Motor OFF | Automatic, below 62 °C |
| Current above about 0.33 A | Motor OFF | Switch power off and on |
| Temperature sensor fault | Motor OFF, fan ON | Automatic, once fixed |

The motor starts 3 seconds after all faults are cleared. Current is ignored for the first 0.5 seconds after starting.

## LCD Display

```
229V 25°C 0.25A
MOTOR ON
```

## How to Upload

1. Open `motor_protection/motor_protection.ino` in the Arduino IDE.
2. Select **Board: Arduino Nano**. If the upload fails, try **Processor: ATmega328P (Old Bootloader)**.
3. Disconnect the regulator wire from the Nano 5V pin while USB is connected.
4. Click **Upload**.

Only the built-in `Wire` library is needed (Arduino AVR Boards 1.8.3 or newer).

## Calibration

- **Voltage:** in NORMAL mode, compare the LCD with a multimeter reading of the mains, taken safely by a qualified person. Then set `CAL_ADC = CAL_ADC x (LCD volts) / (multimeter volts)`.
- **Current:** set `SC_LIMIT` to the limit in amps x 45. About 1.5 times the normal running current is a good start.
- **Temperature:** if your NTC is not 10 kΩ, change `NTC_R25`.

## Author

Om Bhagat, ENTC Department

## License

This project is released under the [MIT License](LICENSE).
