#include <MD_MAX72xx.h>
#include <SPI.h>

// Define MAX7219 pins and hardware type
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CS_PIN 7        // CS (SS) on GPIO 7
#define DIN_PIN 6       // DIN (MOSI) on GPIO 6
#define CLK_PIN 4       // CLK (SCK) on GPIO 4

// Initialize MD_MAX72XX
MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Smiley face pattern for 8x8 LED matrix
byte smiley[] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

void displaySmiley() {
  Serial.println("Displaying smiley on 8x8 LED matrix...");
  for (int row = 0; row < 8; row++) {
    mx.setRow(row, smiley[row]);
  }
  Serial.println("Smiley displayed");
}

void clearMatrix() {
  Serial.println("Clearing 8x8 LED matrix...");
  mx.clear();
  Serial.println("Matrix cleared");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  while (!Serial && millis() < 2000) { delay(10); }
  Serial.println("ESP32-C3 started");

  // Initialize MAX7219
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 3); // Set brightness to ~25% (0-15)
  mx.clear(); // Clear display to prevent random LEDs
  Serial.println("8x8 LED matrix initialized");

  // Test display
  displaySmiley();
  delay(2000);
  clearMatrix();
}

void loop() {
  delay(5000); // Wait 5 seconds
  displaySmiley();
  delay(2000); // Show smiley for 2 seconds
  clearMatrix();
}