# Radar-Style Object Scanner (Wokwi Simulation)

An Arduino Uno sweeps a servo from 0° to 180°, reads distance from an HC-SR04 every 5° and plots it on an OLED radar display. An LED and buzzer raise an alert when the distance is 30 cm or less.

![Circuit](circuit.png.png)

## Components
Arduino Uno, HC-SR04, servo, SSD1306 OLED (128×64), buzzer, red LED, 220 Ω resistor

## Connections
| Component | Arduino pin |
|---|---|
| HC-SR04 TRIG / ECHO | 9 / 10 |
| Servo signal | 6 |
| Buzzer | 7 |
| LED (through 220 Ω to GND) | 8 |
| OLED SDA / SCL | A4 / A5 |

## Working
1. The servo moves in 5° steps.
2. The HC-SR04 sends an ultrasonic pulse and times the echo: distance (cm) = time (µs) × 0.0343 / 2.
3. Angle and distance are converted to screen positions: x = r cos θ, y = r sin θ.
4. Readings up to 100 cm are plotted. At 30 cm or less, the LED and buzzer switch on.

## Run it
Simulation link:https://wokwi.com/projects/484905984340364289

Libraries: Servo, Adafruit GFX Library, Adafruit SSD1306

## Limitation
Wokwi's HC-SR04 reports one manually set distance at every angle, so this does not detect separate objects. Testing on real hardware is the next step.
