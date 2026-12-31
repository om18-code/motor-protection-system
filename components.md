# Components List

Parts used in this project. See the [circuit diagram](circuit/circuit_diagram.png).

## Main Modules

| Component | Value / Type | Qty |
|---|---|---|
| Arduino Nano | ATmega328P | 1 |
| LCD with I2C adapter | 16x2 | 1 |
| Relay module | 5 V | 1 |
| DC motor | 5 V | 1 |
| Cooling fan | 5 V | 1 |
| Buzzer | 5 V (active) | 1 |

## Power Supply

| Component | Value / Type | Qty |
|---|---|---|
| Transformer 1 (main) | 230 V to 9 V, 2 A | 1 |
| Transformer 2 (sensing) | 230 V to 9 V, 1 A | 1 |
| Voltage regulator | 7805 | 2 |
| Heatsink (for 7805) | TO-220 | 2 |

## Semiconductors

| Component | Value / Type | Qty |
|---|---|---|
| Diode (Diodes 1–5, 7, 8) | 1N4007 | 7 |
| Zener diode | 5.1 V | 1 |
| Transistor (fan driver) | BD139 | 1 |
| Transistor (buzzer driver) | BC547 | 1 |
| LED | Status indicators | 5 |

## Resistors

| Value | Use | Qty |
|---|---|---|
| 33 kΩ | Voltage sensing divider | 1 |
| 6.8 kΩ | Voltage sensing divider | 1 |
| 2.2 kΩ | NTC divider | 1 |
| 1 kΩ | LEDs (5) and A2 input (1) | 6 |
| 510 Ω | BD139 base | 1 |
| 4.7 kΩ | BC547 base | 1 |
| 0.22 Ω, 3 W | Current sensing | 1 |

## Capacitors

| Value | Use | Qty |
|---|---|---|
| 4700 µF, 50 V | Main filter | 1 |
| 100 µF | Regulator outputs | 2 |
| 10 µF | Sensing supply filter | 1 |
| 0.33 µF | Regulator inputs | 2 |
| 0.1 µF | Regulator outputs (2) and motor (1) | 3 |

## Sensors and Controls

| Component | Value / Type | Qty |
|---|---|---|
| NTC thermistor | 10 kΩ | 1 |
| Potentiometer (test knob) | 10 kΩ | 1 |
| Test switch | SPDT | 1 |
