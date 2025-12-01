/*
  PIR Motion Sensor Sketch for ESP32-C3 Super Mini
  
  This sketch detects motion using an HC-SR501 PIR sensor and
  displays the motion status on a 16x2 LCD via an I2C multiplexer.
  It also plays a short melody using a passive buzzer.

  The circuit:
  - VCC pin of HC-SR501 to 5V on ESP32-C3
  - GND pin of HC-SR501 to GND on ESP32-C3
  - OUT pin of HC-SR501 to digital pin 10 on ESP32-C3

  - Passive Buzzer
  - VCC pin of buzzer to 3.3V on ESP32-C3
  - GND pin of buzzer to GND on ESP32-C3
  - I/O pin of buzzer to digital pin 0 on ESP32-C3

  - LED with a current-limiting resistor
  - VCC pin of LED to 3.3V on ESP32-C3
  - GND pin of LED to GND on ESP32-C3
  - I/O pin of LED to digital pin 0 on ESP32-C3

  - 16x2 LCD with I2C Backpack
  - Connect the I2C multiplexer to the ESP32's I2C pins (GPIO 21 and GPIO 22).
  - SDA pin on multiplexer to GPIO 21 on ESP32
  - SCL pin on multiplexer to GPIO 22 on ESP32
  - Connect the LCD's I2C backpack to Channel 2 on the multiplexer.

  Created by a large language model.
  Updated: August 23, 2025
*/

// Include necessary libraries. You may need to install them from the Library Manager.
#include <LiquidCrystal_I2C.h> // Library for I2C LCD
#include <Wire.h> // Library for I2C communication

// Note: You will need to create a file named 'pitches.h' in the same folder
// as your sketch and paste the content from the Arduino 'toneMelody' example.
#include "pitches.h"

// Define the pin where the PIR sensor's OUT pin is connected.
const int pirPin = 10;
// Define the pin for the passive buzzer and LED.
const int buzzerPin = 0; // The same pin can be used for both the buzzer and the LED.

// I2C Multiplexer address (default is 0x70)
#define TCAADDR 0x70

// LCD object with the I2C address and dimensions (16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2); // Default I2C address for PCF8574 is 0x27

// These variables track the current and previous states to detect changes.
int motionState = 0;
int lastMotionState = 0;

// The melody to be played: C, G, A, G, B, C
int melody[] = {
  NOTE_C4, NOTE_G3, NOTE_A3, NOTE_G3, NOTE_B3, NOTE_C4
};

// Note durations: 4 = quarter note, 8 = eighth note, etc.
int noteDurations[] = {
  4, 8, 8, 4, 4, 4
};

// Function to select the I2C multiplexer channel.
void tca_select_channel(uint8_t i) {
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();
}

// Function to play a simple buzzer melody.
void playBuzzerMelody() {
  // Turn on the LED while the melody plays.
  digitalWrite(buzzerPin, HIGH);

  // Iterate over the notes of the melody.
  for (int thisNote = 0; thisNote < 6; thisNote++) {
    // Calculate the duration of each note.
    int noteDuration = 1000 / noteDurations[thisNote];
    tone(buzzerPin, melody[thisNote], noteDuration);
    // Add a small pause between notes to make them distinct.
    delay(noteDuration + 50); 
    // Stop the tone playing.
    noTone(buzzerPin);
  }
  // Turn off the LED after the melody is finished.
  digitalWrite(buzzerPin, LOW);
}

void setup() {
  // Set the PIR sensor pin as an INPUT.
  pinMode(pirPin, INPUT);
  // Set the buzzer/LED pin as an OUTPUT.
  pinMode(buzzerPin, OUTPUT);
  // Ensure the buzzer and LED are off at the start.
  digitalWrite(buzzerPin, LOW);

  // Initialize the primary Serial Monitor for debugging.
  Serial.begin(115200); // ESP32 uses a faster baud rate

  // Initialize I2C communication.
  Wire.begin();

  // Initialize the LCD.
  tca_select_channel(2); // Select channel 2 for the LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  // PIR sensors require a warm-up and calibration period.
  Serial.println("PIR sensor calibrating...");
  delay(5000);
  Serial.println("Calibration complete. Sensor active.");
  
  lcd.setCursor(0, 1);
  lcd.print("Sensor Active");
}

void loop() {
  // Read the current value from the PIR sensor's OUT pin.
  motionState = digitalRead(pirPin);

  // Check if the state has changed.
  if (motionState != lastMotionState) {
    if (motionState == HIGH) {
      // Motion is now detected.
      Serial.println("Motion detected - motion state = HIGH");
      
      // Update the LCD display.
      tca_select_channel(2); // Select channel 2
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("!! MOTION DETECTED !!");
      
      // Play the buzzer alert.
      playBuzzerMelody();
    } else {
      // Motion has stopped.
      Serial.println("Motion stopped - motion state = LOW");
      
      // Update the LCD display.
      tca_select_channel(2); // Select channel 2
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("No Motion");
      lcd.setCursor(0, 1);
      lcd.print("Sensor Active");
    }
  }

  // Update the last state for the next loop.
  lastMotionState = motionState;
  
  // A small delay to avoid overwhelming the serial monitor.
  delay(10); 
}
