# Adaptive Reaction Time Arcade

## Project concept
An interactive game that measures the player's visual reaction time using Arduino. To start the game, the player needs to bring their hand within 5 cm of the ultrasonic sensor. When the sensor detects that the hand is close enough, it initiates the waiting phase. After a random delay, the LED lights up, signalling the player to press the button as quickly as possible.
Arduino measures the time between the LED lighting up and the player pressing the button. A photoresistor measures light and allows the device to automatically adjust the LED brightness.
The dashboard displays the player's latest, best, worst and average reaction times, as well as a history of previous attempts. It also allows the player to compare their performance under different lighting conditions.
The game is designed for people who want to practise their reaction time and track their performance over multiple attempts.

## Tier 1

- [x] A clear creative concept with a defined purpose and target user.
- [x] At least two different sensors: ultrasonic sensor and photoresistor.
- [x] At least one output that reacts to sensor data: adaptive LED.
- [x] Serial communication between Arduino and Node-RED.
- [x] Validation and parsing of incoming messages using regular expressions.
- [x] Real-time sensor data displayed on the dashboard.
- [x] At least one chart and one gauge.
- [x] At least two live statistics calculated in Node-RED.
- [x] A threshold alert based on reaction time.
- [x] Raw analog value (0–1023) displayed alongside the converted value.
- [x] Structured and commented Arduino code using functions.

## Components

- ELEGOO UNO R3
- Breadboard
- LED
- 220 Ohm resistor
- Push button
- Ultrasonic sensor
- Photoresistor
- 10 kOhm resistor
- Jumper wires
- USB cable

## Project progress

- [x] Test Arduino with the built-in LED
- [x] Choose the project concept
- [x] Connect and test an external LED
- [x] Test the push button
- [x] Test the ultrasonic sensor
- [x] Implement touchless round activation
- [x] Add random waiting time
- [x] Detect false starts
- [x] Prevent automatic round retriggering
- [x] Connect and test the photoresistor
- [x] Implement adaptive LED brightness
- [x] Establish structured serial communication
- [x] Connect Arduino to Node-RED
- [x] Implement data validation and parsing
- [x] Create a dashboard with live sensor data
- [x] Calculate reaction time statistics
- [x] Add reaction history chart
- [x] Implement game status and threshold feedback
- [x] Compare reaction times under different lighting conditions
- [x] Implement a state machine for continuous sensor updates
- [x] Improve dashboard layout and design
- [ ] Complete project documentation
- [ ] Create wiring diagram
- [ ] Take photos of the physical setup
- [ ] Record demo video
- [ ] Final testing and submission


## Live statistics

The following statistics are calculated in Node-RED:

| Statistic | Purpose |
| --- | --- |
| Latest reaction time | Shows the result of the most recent attempt |
| Best reaction time | Shows the fastest reaction achieved by the player |
| Worst reaction time | Shows the slowest reaction |
| Average reaction time | Helps the player evaluate their overall performance |
| Reaction history | Allows the player to track changes in their reaction time over multiple attempts |
| Lighting analysis | Compares average reaction times under different lighting conditions |

The lighting analysis divides results into three categories based on the raw photoresistor value:

- Low light: 0–149
- Medium light: 150–349
- Bright light: 350–1023

The dashboard displays the number of attempts in each lighting category.
A reaction time of 500 ms or less is considered the target in this game. The dashboard indicates whether the player has achieved this target or exceeded it. The photoresistor provides a raw analog value between 0 and 1023. This value is converted into a relative percentage using "lightRaw / 1023.0 * 100". Both values are displayed on the dashboard. The percentage represents the relative sensor signal, not illumination in lux.

## How to run

### Requirements

- Arduino IDE
- Node.js
- Node-RED
- node-red-node-serialport
- node-red-dashboard

### Instructions

1. Connect the Arduino to the computer using a USB cable.
2. Open the Arduino sketch in Arduino IDE.
3. Select Arduino Uno and the correct COM port (COM3 in my setup).
4. Upload the sketch to the Arduino.
5. Close the Serial Monitor.
6. Open CMD and run "node-red".
7. Open "http://localhost:1880" in a browser.
8. Import the "flows.json" file from the "node-red" folder.
9. Configure the serial port with the correct COM port and a baud rate of 9600.
10. Click Deploy.
11. Open "http://localhost:1880/ui" to access the dashboard.
12. Bring your hand within 5 cm of the ultrasonic sensor to start the game.

## Process & reflection

### Your plan vs. what actually happened
At first, the plan was to make a simple reaction time game. I chose this idea because I have always enjoyed these kinds of mini-games. During development, I decided to add adaptive LED brightness and lighting analysis to make the project more complex.

### The biggest problem and how you solved it

I think the biggest issue was calibrating the photoresistor, since the initial difference in LED brightness was not very noticeable. I tested the sensor under different lighting conditions and adjusted the range of the map() function based on the actual sensor readings. This made the difference in LED brightness more noticeable.

### What you would do differently

I would start the GitHub repository earlier and plan my time in advance. This would give me more time to experiment with additional components and improve the device.

### Which sources or tools you used

Arduino IDE, Node-RED, GitHub, lesson materials, and AI for code assistance, explanations and debugging.
