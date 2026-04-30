# Arduino BinBot

An automated waste sorting system using Arduino, designed to classify and sort waste into wet and dry categories based on sensor inputs.

## Features

- **Ultrasonic Detection**: Detects objects within a specified distance using an ultrasonic sensor.
- **Soil Moisture Classification**: Determines if waste is wet or dry using a soil moisture sensor.
- **Servo Actuation**: Automatically sorts waste by moving a servo motor to designated positions.
- **Serial Monitoring**: Provides real-time feedback via serial output for debugging and monitoring.

## Hardware Requirements

- Arduino board (e.g., Arduino Uno)
- Ultrasonic sensor (HC-SR04 or similar)
  - Trig pin: Digital pin 8
  - Echo pin: Digital pin 9
- Soil moisture sensor
  - Analog pin: A0
- Servo motor
  - Signal pin: Digital pin 7
- Jumper wires and breadboard for connections

## Software Setup

1. **Install Arduino IDE**: Download and install from [arduino.cc](https://www.arduino.cc/en/software).
2. **Install Servo Library**: If not already installed, go to Sketch > Include Library > Manage Libraries, and install "Servo".
3. **Upload Code**:
   - Open `ardunio.ino` in Arduino IDE.
   - Select your board and port.
   - Click Upload.

## Usage

1. Power on the Arduino board.
2. Open Serial Monitor in Arduino IDE (Tools > Serial Monitor) at 9600 baud.
3. Place waste near the ultrasonic sensor.
4. The system will detect the object, classify it, and sort it accordingly.
   - Wet waste: Servo moves to 60° position.
   - Dry waste: Servo moves to 120° position.
5. Monitor the serial output for humidity percentage, distance, and sorting decisions.

## Configuration

Adjust the following variables in the code for your setup:

- `maxDryValue`: Threshold for classifying dry vs. wet waste (default: 5).
- `Ultra_Distance`: Maximum detection distance in cm (default: 15).
- Servo positions: `centerPos`, `wetPos`, `dryPos`.

## Contributing

Feel free to fork this repository and submit pull requests for improvements or bug fixes.

## License

This project is open-source. See LICENSE file for details (if applicable).