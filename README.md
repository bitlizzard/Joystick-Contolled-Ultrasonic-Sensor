# Joystick-Contolled-Ultrasonic-Sensor
<img width="4284" height="5712" alt="IMG_3875" src="https://github.com/user-attachments/assets/c25cdd27-5b96-4b53-9e05-2a95674af883" />


Joystick-Controlled Ultrasonic Radar System

An Arduino-based object detection system that brings together joystick control, servo positioning, ultrasonic distance measurement and real-time visual feedback. You use an analog joystick to turn an HC-SR04 ultrasonic sensor mounted on a servo, and the system continuously measures the distance to whatever the sensor is pointing at. A 16×2 I2C LCD shows the detection status, servo angle and distance, while a red and a green LED show at a glance whether an object is within range.

---

## Table of Contents

- [Features](#features)
- [How It Works](#how-it-works)
- [Hardware Requirements](#hardware-requirements)
- [Wiring](#wiring)
- [Software Requirements](#software-requirements)
- [Software Structure](#software-structure)
- [Configuration](#configuration)
- [Troubleshooting](#troubleshooting)
- [Engineering Goal](#engineering-goal)

---

## Features

- **Manual sweep control.** Pushing the joystick left or right turns the sensor in small 2° steps. Holding the stick to one side keeps the sensor turning, so you can scan an area smoothly by hand.
- **Protected servo range.** The servo is limited to 15°–165°. This keeps it away from its mechanical end stops, where cheap servos often buzz, strain or wear out, and keeps the sensor's wiring from being pulled tight.
- **Ultrasonic distance measurement.** The HC-SR04 sends a 40 kHz sound pulse and times how long the echo takes to come back. The sketch turns that time into a distance in centimetres.
- **Configurable detection threshold.** Any object within **50 cm** counts as detected. You can change the threshold by editing one constant.
- **Live LCD readout.** The top row shows `OBJECT DETECTED` or `CLEAR`. The bottom row shows the current servo angle and the measured distance, for example `A:90° D:34cm`. If nothing is in range, the distance shows as `---`.
- **LED status indicators.** The red LED lights when an object is detected. The green LED lights when the path is clear.
- **Serial Monitor output.** Every measurement is logged with angle, distance and status, which helps with debugging and lets you follow the scan on your computer.
- **Joystick dead zone.** Small movements around the joystick's centre are ignored. Analog joysticks rarely sit at exactly the middle value, so without this filter the servo would drift on its own.
- **Non-blocking timing.** Distance is measured every 500 ms using `millis()`, while the joystick is checked about every 20 ms. The servo stays responsive even though measurements happen less often.

---

## How It Works

When the Arduino powers on, `setup()` starts the Serial Monitor at 9600 baud and sets up the pins: the trigger pin and LEDs as outputs, the echo pin as an input and the joystick button with its internal pull-up resistor. It attaches the servo and moves it to the 90° centre position, then starts the LCD and shows `RADAR SYSTEM` / `Starting...` for two seconds. A short header explaining the controls is printed to the Serial Monitor.

After that, `loop()` runs over and over:

1. **Read the joystick.** `updateServo()` reads the joystick's X axis, which gives a value from 0 to 1023 with about 512 in the middle. If the value is more than 100 below the centre, the servo angle goes down by 2°. If it's more than 100 above, the angle goes up by 2°. Anything in between counts as the dead zone and is ignored.
2. **Move the servo.** The new angle is kept within 15°–165° and sent to the servo.
3. **Check whether it's time to measure.** The sketch compares the current `millis()` time with the time of the last measurement. If at least 500 ms have passed, it takes a new reading. Otherwise it skips the measurement and goes straight back to the joystick.
4. **Measure the distance.** `getDistance()` sends a 10 µs pulse on the trigger pin, which makes the HC-SR04 send out a burst of ultrasound. `pulseIn()` then measures how long the echo pin stays high, which is the time the sound took to reach the object and come back. The distance is that time multiplied by the speed of sound (0.0343 cm/µs) and divided by two, because the sound travels there and back. If no echo arrives within 30 ms, the function returns 400 to mean "nothing in range".
5. **Update the feedback.** The distance is compared with the 50 cm threshold. `updateLEDs()` switches on the red or green LED, `updateDisplay()` writes the status, angle and distance to the LCD and `printSerial()` logs the same information to the Serial Monitor.
6. **Wait briefly.** A 20 ms pause sets how often the joystick is read, which controls how fast the servo turns. At 2° every 20 ms, a full sweep from 15° to 165° takes about 1.5 seconds.

---

## Hardware Requirements

| Component | Qty | Notes |
|---|:---:|---|
| Arduino Uno or Nano | 1 | Any 5 V ATmega328P board. The pin numbers in this README are for these boards. |
| HC-SR04 ultrasonic sensor | 1 | Measures roughly 2–400 cm. Works on 5 V. |
| Servo motor (e.g. SG90) | 1 | A micro servo is strong enough to turn the sensor. |
| Analog joystick module (e.g. KY-023) | 1 | Two potentiometers (X and Y) and a push button. |
| 16×2 LCD with I2C backpack | 1 | PCF8574-based backpack. The I2C address is usually `0x27` or `0x3F`. |
| 5 mm LED, red | 1 | Lights up when an object is detected. |
| 5 mm LED, green | 1 | Lights up when the path is clear. |
| 220 Ω resistor | 2 | One per LED to limit the current. |
| Breadboard and jumper wires | — | For building and testing the circuit. |
| Bracket or mount | 1 | Optional. Holds the sensor on the servo horn. |

---

## Wiring

> **Note:** A servo can draw more current than the Arduino's 5 V pin supplies comfortably, especially when it starts moving. If the Arduino resets or the LCD flickers when the servo moves, power the servo from a separate 5 V supply and connect that supply's GND to the Arduino's GND.

### HC-SR04 ultrasonic sensor

| HC-SR04 pin | Arduino Uno/Nano | Purpose |
|---|---|---|
| VCC | 5V | Power supply |
| Trig | D10 | Starts a measurement when it receives a 10 µs pulse |
| Echo | D11 | Stays high for as long as the echo takes to return |
| GND | GND | Common ground |

### Servo motor

| Servo wire | Arduino Uno/Nano | Purpose |
|---|---|---|
| Signal (orange/yellow) | D9 | Position control signal |
| VCC (red) | 5V | Power (see the note above) |
| GND (brown/black) | GND | Common ground |

### Joystick module

| Joystick pin | Arduino Uno/Nano | Purpose |
|---|---|---|
| VRx | A0 | Horizontal position, used to turn the servo |
| VRy | A1 | Vertical position. Set up in the sketch but not used yet |
| SW | D2 | Push button. Set up with the internal pull-up but not used yet |
| +5V | 5V | Power supply |
| GND | GND | Common ground |

### I2C LCD

| LCD pin | Arduino Uno/Nano | Purpose |
|---|---|---|
| VCC | 5V | Power for the display and backlight |
| GND | GND | Common ground |
| SDA | A4 | I2C data |
| SCL | A5 | I2C clock |

### LEDs

Each LED goes in series with a 220 Ω resistor. The long leg (anode) points towards the Arduino pin and the short leg (cathode) goes to GND.

| Arduino pin | Connection |
|---|---|
| D6 | 220 Ω resistor → green LED anode (long leg). Cathode → GND |
| D7 | 220 Ω resistor → red LED anode (long leg). Cathode → GND |

---

## Software Requirements

- **[Arduino IDE](https://www.arduino.cc/en/software)** 1.8.x or 2.x.
- **One library** from the Library Manager. Open **Sketch → Include Library → Manage Libraries**, search for it and click **Install**:

| Library | Author | Purpose |
|---|---|---|
| `LiquidCrystal I2C` | Frank de Brabander | Writes text to the LCD through the I2C backpack |

`Servo` and `Wire` come with the Arduino IDE and don't need to be installed.

---

## Software Structure

The sketch is split into small functions that each do one job. `loop()` calls them in order, which keeps the program easy to read and change.

| Function | Responsibility |
|---|---|
| `setup()` | Runs once at start-up. Sets up the pins, servo, LCD and Serial Monitor and shows the start screen. |
| `updateServo()` | Reads the joystick's X axis, applies the dead zone, changes the angle by one step and keeps it within the allowed range. |
| `getDistance()` | Triggers the HC-SR04, measures the echo time and returns the distance in centimetres, or 400 if no echo comes back. |
| `updateLEDs()` | Switches the red or green LED on depending on whether the distance is within the threshold. |
| `updateDisplay()` | Clears the LCD and writes the status on the top row and the angle and distance on the bottom row. |
| `printSerial()` | Prints angle, distance and status as one line to the Serial Monitor. |
| `loop()` | Updates the servo on every pass and runs a new measurement and feedback cycle every 500 ms. |

---

## Configuration

All settings are constants at the top of the sketch. Change a value and upload the sketch again.

| Constant | Default | Description |
|---|---|---|
| `minAngle` | `15` | Lowest servo angle in degrees |
| `maxAngle` | `165` | Highest servo angle in degrees |
| `servoStep` | `2` | Degrees the servo turns per joystick reading. Higher values turn faster but less smoothly |
| `joystickCenter` | `512` | The joystick's resting value. Adjust it if your joystick rests noticeably off-centre |
| `deadZone` | `100` | How far the joystick must move from the centre before the servo reacts |
| `detectionDistance` | `50` | Distance in cm at or below which an object counts as detected |
| `measurementInterval` | `500` | Time between distance measurements, in milliseconds |
| `servoPin`, `trigPin`, `echoPin` | `9`, `10`, `11` | Pins for the servo and ultrasonic sensor |
| `greenLED`, `redLED` | `6`, `7` | Pins for the status LEDs |

The LCD is created with `LiquidCrystal_I2C lcd(0x27, 16, 2);`. If your backpack uses another address, `0x3F` is the most common alternative, so change the first argument.

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| The servo moves slowly on its own | Joystick rests off-centre | Print `analogRead(A0)` to the Serial Monitor with the stick at rest, then set `joystickCenter` to that value or increase `deadZone`. |
| The servo turns the wrong way | Joystick mounted rotated | Swap the `-=` and `+=` in `updateServo()`, or turn the joystick module around. |
| The Arduino resets or the LCD flickers when the servo moves | Servo draws too much current | Power the servo from a separate 5 V supply with a shared GND. |
| Distance always shows `---` | Trig and Echo swapped, or no echo | Check that Trig is on D10 and Echo on D11. Point the sensor at a flat, hard surface within 2 m to test it. |
| Distance readings jump around | Soft, angled or small objects | Soft materials absorb sound and angled surfaces reflect it away. Flat, hard objects facing the sensor give the most stable readings. |
| The red LED stays on with nothing in front | The sensor picks up the mount or table | Make sure nothing is right in front of the sensor, and tilt it slightly upward if it's picking up the table. |
| LCD backlight is on but there's no text | Wrong I2C address | Upload an I2C scanner sketch and put the address it finds in the `lcd` constructor. |
| LCD shows a row of solid blocks | Contrast set wrong | Turn the potentiometer on the back of the I2C backpack. |
| Serial Monitor shows garbled characters | Baud rate mismatch | Set the Serial Monitor to **9600** baud. |

---

## Engineering Goal

The goal of the project was to build a compact embedded system that combines user input, physical actuator control, environmental sensing and several kinds of feedback in one interactive device. Along the way it covers analog and digital I/O, sensor integration, servo control, I2C communication, non-blocking timing with `millis()`, input filtering and modular programming in C/C++ with the Arduino framework.

---

## Contributing

Contributions, bug reports and suggestions are welcome.
