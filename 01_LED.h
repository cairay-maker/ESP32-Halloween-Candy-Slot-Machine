/*
  ESP32-C3 SuperMini Built-in LED Blink and I2C Setup
  
  This sketch demonstrates two key functions:
  1. Blinking the built-in LED on the ESP32-C3 SuperMini (connected to GPIO8).
  2. Initializing the I2C bus for communication with devices like a multiplexer.

  The ESP32-C3 allows you to choose your own I2C pins, unlike some boards.
  For this example, we will use GPIO5 as SDA and GPIO6 as SCL.
*/

#include <Wire.h> // Include the I2C library for communication

// Define the pin numbers for the built-in LED and the I2C bus.
const int ledPin = 0;
const int sdaPin = 8;
const int sclPin = 9;

// The setup() function runs once when you press reset or power the board.
void setup() {
  // Initialize the Serial Monitor for debugging and status messages.
  Serial.begin(115200);
  Serial.println("Starting up..."); // Added debug message
  
  // Initialize the LED pin as an output.
  pinMode(ledPin, OUTPUT);

  // Initialize the I2C bus with our chosen SDA and SCL pins.
  Wire.begin(sdaPin, sclPin);
  Serial.println("I2C bus initialized.");
}

// The loop() function runs over and over again forever.
void loop() {
  // === LED Blink Code ===
  // Turn the LED ON by writing a LOW value to the pin.
  // This is because the LED's logic is inverted (active-low).
  digitalWrite(ledPin, LOW);
  Serial.println("LED is ON"); // Added debug message
  
  // Wait for 1 second (1000 milliseconds).
  delay(1000);
  
  // Turn the LED OFF by writing a HIGH value to the pin.
  digitalWrite(ledPin, HIGH);
  Serial.println("LED is OFF"); // Added debug message
  
  // Wait for another 1 second.
  delay(1000);
}
