#include <Servo.h>

Servo servo1;

// Ultrasonic Sensor Pins
const int trigPin = 8;
const int echoPin = 9;

// Soil Moisture Sensor Pin
const int potPin = A0;

// Variables
long duration;
int distance = 0;
int soil = 0;
int fsoil = 0;

// Settings
int maxDryValue = 5;       // Above this = Wet waste
int Ultra_Distance = 15;   // Detection distance in cm

// Servo Positions (adjust if needed)
const int centerPos = 90;  
const int wetPos = 60;     // Left side
const int dryPos = 120;    // Right side

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  servo1.attach(7);

  // Start centered
  servo1.write(centerPos);
  delay(1000);

  // Detach to stop vibration
  servo1.detach();

  Serial.println("Soil Sensor     Ultrasonic     Servo");
}

void loop() {

  distance = 0;
  fsoil = 0;

  // Average ultrasonic readings
  for (int i = 0; i < 2; i++) {

    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH);

    distance += duration * 0.034 / 2;

    delay(10);
  }

  distance = distance / 2;

  // Detect object
  if (distance < Ultra_Distance && distance > 1) {

    delay(500);

    // Read soil moisture 3 times
    for (int i = 0; i < 3; i++) {

      soil = analogRead(potPin);

      soil = constrain(soil, 485, 1023);

      fsoil += map(soil, 485, 1023, 100, 0);

      delay(75);
    }

    fsoil = fsoil / 3;

    Serial.print("Humidity: ");
    Serial.print(fsoil);
    Serial.print("%    Distance: ");
    Serial.print(distance);
    Serial.print(" cm");

    // Attach servo before movement
    servo1.attach(7);

    // Wet Waste
    if (fsoil > maxDryValue) {

      Serial.println("     ==> WET Waste");

      servo1.write(wetPos);
      delay(2000);
    }

    // Dry Waste
    else {

      Serial.println("     ==> DRY Waste");

      servo1.write(dryPos);
      delay(2000);
    }

    // Return to center
    servo1.write(centerPos);
    delay(800);

    // Detach to stop vibration
    servo1.detach();

    // Prevent multiple detections
    delay(1500);
  }

  delay(500);
}
