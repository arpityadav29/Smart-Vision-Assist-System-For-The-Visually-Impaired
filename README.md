# Smart Vision Assist System for the Visually Impaired

An obstacle detection assistive device that helps visually impaired users navigate safely by providing real-time audio feedback based on obstacle proximity.

## Overview
This project uses an ultrasonic sensor to continuously scan for obstacles in the user's path. The system provides intuitive audio feedback through a buzzer — beep frequency increases as the user gets closer to an obstacle, turning into a continuous tone at very close range.

## Hardware Used
- Arduino UNO
- HC-SR04 Ultrasonic Distance Sensor
- Buzzer
- (Optional) Wearable enclosure / walking stick mount

## How It Works
1. Ultrasonic sensor emits sound waves and measures the time taken for the echo to return.
2. Distance is calculated from the echo duration.
3. Based on distance:
   - **> 100 cm** → No alert (path clear)
   - **20–100 cm** → Beeping alert, frequency increases as obstacle nears
   - **< 20 cm** → Continuous alert tone (danger zone)

## Circuit Connections
| Component | Arduino Pin |
|-----------|-------------|
| Ultrasonic TRIG | D9 |
| Ultrasonic ECHO | D10 |
| Buzzer | D6 |

## Future Improvements
- Add vibration motor for silent feedback option
- Multi-sensor array for wider coverage (left/right/front)
- Rechargeable battery pack with wearable design

## Tech Stack
`Embedded C/C++` `Arduino` `Ultrasonic Sensor` `Assistive Technology`
