/*
  Combined PIR Motion Sensor, LCD, and LED Matrix Sketch for ESP32-C3 Super Mini

  This sketch integrates three main components:
  1. An HC-SR501 PIR sensor to detect motion.
  2. A 16x2 LCD via an I2C multiplexer to display status messages.
  3. An 8x8 LED matrix display to show animations based on motion.
  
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

  - 8x8 LED Matrix Display (MAX7219)
  - VCC pin of MAX7219 to 5V on ESP32-C3
  - GND pin of MAX7219 to GND on ESP32-C3
  - DIN pin of MAX7219 to GPIO 6 (SPI MOSI)
  - CS pin of MAX7219 to GPIO 7 (SPI SS)
  - CLK pin of MAX7219 to GPIO 4 (SPI SCK)

  Created by a large language model.
  Updated: August 23, 2025
*/

// Include necessary libraries. You may need to install them from the Library Manager.
#include <LiquidCrystal_I2C.h> // Library for I2C LCD
#include <Wire.h>              // Library for I2C communication
#include <MD_Parola.h>         // Library for text and animations on LED matrix
#include <MD_MAX72xx.h>        // Library for low-level LED matrix control
#include <SPI.h>               // Library for SPI communication with MAX7219

// Note: You will need to create a file named 'pitches.h' in the same folder
// as your sketch and paste the content from the Arduino 'toneMelody' example.
#include "pitches.h"

// Define the pin where the PIR sensor's OUT pin is connected.
const int pirPin = 10;
// Define the pin for the passive buzzer and LED.
const int buzzerPin = 0;

// I2C Multiplexer address (default is 0x70)
#define TCAADDR 0x70

// LCD object with the I2C address and dimensions (16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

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

// --- MAX7219 LED Matrix Definitions ---

// Define the pins for the MAX7219.
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CS_PIN 7

// Create a MD_Parola object for text and animations.
MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
// Create a separate MD_MAX72XX object for low-level pixel manipulation.
MD_MAX72XX M = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// Define the heart shapes and flatline using a bitmap array.
const uint8_t tinyHeartBitmap[8] = {
  0b00000000,
  0b00000000,
  0b00000000,
  0b00101000,
  0b00111000,
  0b00010000,
  0b00000000,
  0b00000000
};

const uint8_t smallHeartBitmap[8] = {
  0b00000000,
  0b00000000,
  0b00101000,
  0b01111100,
  0b01111100,
  0b00111000,
  0b00010000,
  0b00000000
};

const uint8_t bigHeartBitmap[8] = {
  0b00000000,
  0b00101000,
  0b01111100,
  0b11111110,
  0b11111110,
  0b01111100,
  0b00111000,
  0b00010000
};

const uint8_t flatlineBitmap[8] = {
  0b00000000,
  0b00000000,
  0b00000100,
  0b00100100,
  0b11111111,
  0b00000000,
  0b00000000,
  0b00000000
};


const uint8_t smileyChar[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

// Variables for the heart animation and timing.
unsigned long lastHeartBeat = 0;
const int heartBeatDelay = 300;
bool isHeartSmall = true;
unsigned long lastMotionTime = 0;
const long motionDisplayDuration = 5000;

// Variable for the flatline animation.
int scrollOffset = 0;

// Function to select the I2C multiplexer channel.
void tca_select_channel(uint8_t i) {
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();
}

// Function to play a simple buzzer melody.
void playBuzzerMelody() {
  // Set the pin to OUTPUT mode and turn it on to play the melody.
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, HIGH);
  for (int thisNote = 0; thisNote < 6; thisNote++) {
    int noteDuration = 1000 / noteDurations[thisNote];
    tone(buzzerPin, melody[thisNote], noteDuration);
    delay(noteDuration + 50); 
    noTone(buzzerPin);
  }
  digitalWrite(buzzerPin, LOW);
  // After the melody, set the pin back to INPUT to prevent static.
  pinMode(buzzerPin, INPUT);
}

// Function to draw a shape from a bitmap array to the LED matrix display with a horizontal offset.
void drawFromBitmap(const uint8_t* bitmap, int xOffset) {
  // Iterate through each row of the bitmap.
  for (int i = 0; i < 8; i++) {
    // Iterate through each column of the bitmap.
    for (int j = 0; j < 8; j++) {
      // Check if the current pixel in the bitmap is lit (1).
      if ((bitmap[i] >> (7 - j)) & 1) {
        // Calculate the new x position with the offset.
        int x = j + xOffset;
        // Draw the pixel only if it is within the matrix's boundaries.
        if (x >= 0 && x < 8) {
          M.setPoint(i, x, true);
        }
      }
    }
  }
}

// Function to run the heart animation (pumping) for motion detected state.
void motionHeartAnimation() {
  // Check if it's time to update the heart state.
  if (millis() - lastHeartBeat > heartBeatDelay) {
    lastHeartBeat = millis();
    isHeartSmall = !isHeartSmall;
    if (isHeartSmall) {
      M.clear(); // Clear before drawing a new shape
      drawFromBitmap(smallHeartBitmap, 0);
    } else {
      M.clear(); // Clear before drawing a new shape
      drawFromBitmap(bigHeartBitmap, 0);
    }
  }
}

// Function to run the flatline animation (scrolling continuously from left to right) for no motion state.
void noMotionFlatlineAnimation() {
  // Check if it's time to update the scroll position.
  if (millis() - lastHeartBeat > heartBeatDelay) {
    lastHeartBeat = millis();
    scrollOffset++; // Move one column to the right.
    
    // Reset to 0 to create a seamless loop.
    if (scrollOffset >= 8) {
      scrollOffset = 0;
    }
  }
  // Clear the display once before drawing the two bitmaps.
  M.clear();
  // Draw the main flatline at the current scroll position.
  drawFromBitmap(flatlineBitmap, scrollOffset);
  // Draw the second, wrapping flatline, positioned to the left.
  drawFromBitmap(flatlineBitmap, scrollOffset - 8);
}

void setup() {
  pinMode(pirPin, INPUT);
  // Set the buzzer pin as an INPUT to prevent static noise when not in use.
  pinMode(buzzerPin, INPUT);

  Serial.begin(115200);

  // Initialize I2C communication.
  Wire.begin();

  // Initialize the LCD.
  tca_select_channel(2);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  // Initialize the MAX7219 LED matrix.
  P.begin();
  P.setIntensity(3); // Set brightness
  M.begin();

  Serial.println("PIR sensor calibrating...");
  delay(5000);
  Serial.println("Calibration complete. Sensor active.");
  
  lcd.setCursor(0, 1);
  lcd.print("Sensor Active");
}

void loop() {
  motionState = digitalRead(pirPin);

  // Check if the motion state has changed to HIGH (motion detected)
  if (motionState == HIGH && lastMotionState == LOW) {
    Serial.println("Motion detected - motion state = HIGH");
    lastMotionTime = millis();
    
    // Reset animation variables for a clean start.
    scrollOffset = 0;

    // Update the LCD display.
    tca_select_channel(2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("!! MOTION DETECTED !!");
    
    // Play the buzzer alert.
    playBuzzerMelody();
  } 
  // Check if the motion state has changed to LOW (no motion detected)
  else if (motionState == LOW && lastMotionState == HIGH) {
    Serial.println("Motion stopped - motion state = LOW");
  }

  // --- LCD and LED Matrix Display Logic ---
  // If motion was recently detected (within the duration), run the heart animation and display the "MOTION DETECTED" message.
  if (millis() - lastMotionTime < motionDisplayDuration) {
    motionHeartAnimation();

    // Check if the LCD should switch back to the "No Motion" display.
    if (lastMotionState == HIGH && motionState == LOW && (millis() - lastMotionTime) >= motionDisplayDuration) {
      tca_select_channel(2);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("No Motion");
      lcd.setCursor(0, 1);
      lcd.print("Sensor Active");
    }
  } 
  // If no motion, run the flatline scrolling animation and display "No Motion" on the LCD.
  else {
    noMotionFlatlineAnimation();
    tca_select_channel(2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("No Motion");
    lcd.setCursor(0, 1);
    lcd.print("Sensor Active");
  }

  // Update the last state for the next loop.
  lastMotionState = motionState;
  
  // A small delay to avoid overwhelming the serial monitor.
  delay(10); 
}
