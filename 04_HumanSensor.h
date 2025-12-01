/*
  PIR Motion Sensor Sketch
  
  This sketch detects motion using an HC-SR501 PIR sensor
  and prints a message to the Serial Monitor.

  The circuit:
  - VCC pin of HC-SR501 to 5V on Arduino
  - GND pin of HC-SR501 to GND on Arduino
  - OUT pin of HC-SR501 to digital pin 10 on Arduino

  Created by a large language model.
  Updated: August 23, 2025
*/

// Define the pin where the PIR sensor's OUT pin is connected.
const int pirPin = 10;

// This variable will store the state of the PIR sensor (HIGH or LOW).
int motionState = 0;

void setup() {
  // Set the PIR sensor pin as an INPUT.
  // The sensor will send a HIGH signal when it detects motion.
  pinMode(pirPin, INPUT);

  // Initialize the Serial Monitor to display output.
  // We use 9600 baud rate, which is a common speed for serial communication.
  Serial.begin(9600);
}

void loop() {
  // Read the value from the PIR sensor's OUT pin.
  // digitalRead() will return HIGH (1) if motion is detected, and LOW (0) otherwise.
  motionState = digitalRead(pirPin);

  // Check if the sensor has gone HIGH (motion detected).
  if (motionState == HIGH) {
    // If motion is detected, print a message to the Serial Monitor.
    Serial.println("Motion detected!");

    // You can add other actions here, like turning on an LED or a buzzer.
    // For example:
    // digitalWrite(ledPin, HIGH); 
  } else {
    // If the sensor is LOW (no motion), print a different message.
    Serial.println("No motion.");
    
    // You can also add actions for when there is no motion.
    // For example:
    // digitalWrite(ledPin, LOW);
  }

  // A small delay to prevent the Serial Monitor from being flooded with data.
  // You can adjust this value to change how frequently the sensor is checked.
  delay(1000); 
}
