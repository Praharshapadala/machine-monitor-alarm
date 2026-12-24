# machine-monitor-alarm
Arduino Nano alarm that detects machine overload, overheating and idle power use
# Machine Overload, Overheat and Idle-Power Alarm

An Arduino Nano based system that watches a motor's current and
temperature and raises an alarm when something is wrong.

## Problem
Overloading and overheating can damage a machine. A machine left
running without doing work also wastes electricity. These problems
often go unnoticed until there is damage or a high power bill.

## Solution
The system measures current and temperature continuously and warns
the user with LEDs and a buzzer.

## Block Diagram
    ACS712 (current) ----\
                          Arduino Nano ---> LEDs and Buzzer
    LM35 (temperature) --/

## Components
| Component | Purpose |
|---|---|
| Arduino Nano | Controller |
| ACS712 (5 A) | Measures current |
| LM35 | Measures temperature |
| 3 LEDs, 3 x 220 ohm resistors | Show the fault type |
| Active buzzer | Sound alert |
| 12 V DC motor and adapter | The machine being monitored |
| 1N4007 diode | Protects against motor voltage spikes |

## Connections
| Part | Arduino Pin |
|---|---|
| ACS712 OUT | A0 |
| LM35 OUT | A1 |
| Overload LED | D2 |
| Overheat LED | D3 |
| Idle LED | D4 |
| Buzzer | D8 |

The ACS712 is connected in series with the motor.

## Working
| Condition | Trigger | Alert |
|---|---|---|
| Normal | 0.40 to 1 A, 50 °C or below | None |
| Overload | Above 1 A for 2 s | Red LED, continuous buzzer |
| Overheat | Above 50 °C | Orange LED, continuous buzzer |
| Idle | 0.08 to 0.40 A for 30 s | Yellow LED, beeping |

The 2-second delay ignores the brief current surge when a motor
starts. The limits must be tuned for each motor.

## Simulation
Tested in Wokwi using `simulation.ino`. Two potentiometers stand
in for the current and temperature sensors.

## Applications
Workshops, small industries, water pumps and lab equipment.

## Future Scope
- Automatic power cut-off using a relay
- Phone alerts using ESP32
- LCD display for live readings
- Logging of wasted energy

## Status
Simulation complete. Hardware build is developing.

