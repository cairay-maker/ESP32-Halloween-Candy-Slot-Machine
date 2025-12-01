//Remove Humming Sound

#include "Pitches.h"

// Pin definitions
#define BUTTON_PIN 3      // Active-high button on GPIO 3
#define BUZZER_PIN 1      // Buzzer connected to GPIO 1

// Constants
const unsigned long debounceDelay = 50; // Button debounce time in ms
const unsigned long printInterval = 500; // Interval for periodic button state prints in ms
const int analogThreshold = 3000; // Analog threshold for HIGH (>3000) vs LOW (<=3000)
const unsigned long noteDuration = 100; // Duration of test note in ms (100ms)

// Button variables
bool lastButtonState = false; // Last debounced button state (true = HIGH, false = LOW)
unsigned long lastStateChangeTime = 0; // Time of last state change
unsigned long lastPrintTime = 0; // Last time button state was printed
bool isButtonPressed = false; // Tracks if button is currently pressed

// Buzzer variables
bool isBuzzerActive = false; // Tracks if buzzer is playing
unsigned long buzzerStartTime = 0; // Time when buzzer started

void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);
  while (!Serial && millis() < 2000) { /* Wait */ }
  Serial.println("Buzzer Test Sketch - ESP32-C3 Super Mini");
  Serial.println("Button: GPIO 3 (active-high, 10k pull-down)");
  Serial.println("Buzzer: GPIO 1 (plays NOTE_E5 for 100ms on button press)");
  Serial.println("Using analogRead(): >3000 = HIGH, <=3000 = LOW");
  Serial.println("Expected: Analog ~4095 (HIGH) when pressed, ~0 (LOW) when not pressed");
  Serial.println("--- Starting ---");

  // Initialize pins
  pinMode(BUTTON_PIN, INPUT); // Active-high, external 10k pull-down
  pinMode(BUZZER_PIN, OUTPUT); // Buzzer pin
  digitalWrite(BUZZER_PIN, LOW); // Ensure buzzer is off at start
}

void loop() {
  unsigned long currentMillis = millis();

  // Handle button using analogRead()
  int analogValue = analogRead(BUTTON_PIN); // Raw analog value (0–4095)
  bool currentButtonState = analogValue > analogThreshold; // HIGH if >3000, LOW otherwise

  // Periodic button state print (every 500ms)
  if (currentMillis - lastPrintTime >= printInterval) {
    Serial.print("Analog Read: ");
    Serial.print(analogValue);
    Serial.print(", Computed State: ");
    Serial.print(currentButtonState ? "HIGH" : "LOW");
    Serial.print(", isButtonPressed: ");
    Serial.println(isButtonPressed ? "Pressed" : "Released");
    lastPrintTime = currentMillis;
  }

  // Handle button state changes with debouncing
  if (currentButtonState != lastButtonState && currentMillis - lastStateChangeTime >= debounceDelay) {
    lastStateChangeTime = currentMillis;
    lastButtonState = currentButtonState; // Update debounced state
    if (currentButtonState && !isButtonPressed) {
      // Rising edge: Button pressed
      isButtonPressed = true;
      Serial.print("Button Pressed, Analog Value: ");
      Serial.println(analogValue);
      // Play test note (E5, 100ms)
      tone(BUZZER_PIN, NOTE_E5);
      buzzerStartTime = currentMillis;
      isBuzzerActive = true;
    } else if (!currentButtonState && isButtonPressed) {
      // Falling edge: Button released
      isButtonPressed = false;
      Serial.print("Button Released, Analog Value: ");
      Serial.println(analogValue);
    }
  }

  // Handle buzzer timing
  if (isBuzzerActive && currentMillis - buzzerStartTime >= noteDuration) {
    // Stop note
    noTone(BUZZER_PIN);
    pinMode(BUZZER_PIN, OUTPUT); // Ensure pin is OUTPUT
    digitalWrite(BUZZER_PIN, LOW); // Set to LOW to prevent humming
    isBuzzerActive = false;
    Serial.println("Buzzer stopped");
  }

  // Ensure buzzer pin is LOW when not active
  if (!isBuzzerActive) {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
  }
}