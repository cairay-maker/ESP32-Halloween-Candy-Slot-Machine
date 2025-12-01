// Test rotary encoder on ESP32-C3 Super Mini
// Encoder: CLK=GPIO 21, DT=GPIO 20, SW=GPIO 10, VCC=3.3V, GND
// 2.2k pull-down resistors and 0.1uF capacitors on GPIO 21, 20, 10
// Monitors rotation, EndcoderButton presses, and pin states

// Pin definitions
#define CLK_PIN 21    // Encoder CLK
#define DT_PIN 20     // Encoder DT
#define SW_PIN 10     // Encoder SW

// Encoder variables
volatile int encoderPos = 0;  // Encoder position
int lastCLK = HIGH;           // Last CLK state
int lastEndcoderButtonState = HIGH;   // Last SW state
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // ms
unsigned long lastPrint = 0;
const unsigned long printInterval = 500; // ms

void setup() {
  Serial.begin(115200);
  delay(1000); // Wait for Serial
  while (!Serial && millis() < 2000) { delay(10); }
  Serial.println("ESP32-C3 Encoder Test");
  Serial.println("Encoder: CLK=GPIO 21, DT=GPIO 20, SW=GPIO 10, VCC=3.3V, GND");
  Serial.println("Add 2.2k pull-down resistors and 0.1uF capacitors on GPIO 21, 20, 10");
  Serial.println("Rotate encoder or press EndcoderButton to test");
  Serial.println("Disconnected pins should read LOW (~0V, <0.4V)");

  // Initialize pins
  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);
  pinMode(SW_PIN, INPUT);
}

void loop() {
  // Read encoder CLK, DT, SW
  int currentCLK = digitalRead(CLK_PIN);
  int currentDT = digitalRead(DT_PIN);
  int currentEndcoderButton = digitalRead(SW_PIN);

  // Detect rotation
  if (currentCLK != lastCLK) {
    if (currentCLK == LOW && lastCLK == HIGH) { // Falling edge on CLK
      if (currentDT == LOW) {
        encoderPos++; // Clockwise
        Serial.print("Clockwise, Position: ");
        Serial.println(encoderPos);
      } else {
        encoderPos--; // Counterclockwise
        Serial.print("Counterclockwise, Position: ");
        Serial.println(encoderPos);
      }
    }
  }
  lastCLK = currentCLK;

  // Detect EndcoderButton press (debounced)
  if (currentEndcoderButton != lastEndcoderButtonState) {
    unsigned long currentTime = millis();
    if (currentTime - lastDebounceTime > debounceDelay) {
      if (currentEndcoderButton == LOW) {
        Serial.println("EndcoderButton Pressed");
      } else {
        Serial.println("EndcoderButton Released");
      }
      lastDebounceTime = currentTime;
    }
  }
  lastEndcoderButtonState = currentEndcoderButton;

  // Print pin states every 500ms
  if (millis() - lastPrint >= printInterval) {
    Serial.println("--- Pin States ---");
    Serial.print("CLK (GPIO 21): "); Serial.println(digitalRead(CLK_PIN) == HIGH ? "HIGH" : "LOW");
    Serial.print("DT (GPIO 20): "); Serial.println(digitalRead(DT_PIN) == HIGH ? "HIGH" : "LOW");
    Serial.print("SW (GPIO 10): "); Serial.println(digitalRead(SW_PIN) == HIGH ? "HIGH" : "LOW");
    lastPrint = millis();
  }
}
========================
// 8x8LED + Encoder
#include <MD_MAX72xx.h>
#include "Bitmaps.h"
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CS_PIN 7
#define DIN_PIN 6
#define CLK_PIN 4
#define CLK_PIN_ENC 21
#define DT_PIN 20
MD_MAX72XX M = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
int brightness = 8;
int lastCLKState = 0;

void setup() {
  Serial.begin(115200);
  pinMode(CLK_PIN_ENC, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  lastCLKState = digitalRead(CLK_PIN_ENC);
  M.begin();
  M.control(MD_MAX72XX::SHUTDOWN, 0);
  M.control(MD_MAX72XX::INTENSITY, brightness);
  M.control(MD_MAX72XX::TEST, 1); // Test mode: all LEDs on
  Serial.println("MAX7219 Test Mode: All LEDs On");
  delay(1000);
  M.control(MD_MAX72XX::TEST, 0);
  M.clear();
  Serial.println("Displaying candy bitmap...");
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if ((candyBitmap[i] >> (7 - j)) & 1) {
        M.setPoint(i, j, true);
      }
    }
  }
  Serial.print("MAX7219 Brightness: ");
  Serial.println(brightness);
}

void loop() {
  int currentCLKState = digitalRead(CLK_PIN_ENC);
  if (currentCLKState != lastCLKState) {
    int currentDTState = digitalRead(DT_PIN);
    if (currentDTState != currentCLKState) {
      brightness = constrain(brightness + 1, 0, 15);
    } else {
      brightness = constrain(brightness - 1, 0, 15);
    }
    M.control(MD_MAX72XX::INTENSITY, brightness);
    Serial.print("MAX7219 Brightness: ");
    Serial.println(brightness);
    lastCLKState = currentCLKState;
  }
}