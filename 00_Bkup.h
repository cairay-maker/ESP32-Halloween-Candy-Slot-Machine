#include <LiquidCrystal_I2C.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <MD_Parola.h>
#include "Pitches.h"
#include "Characters.h"
#include "Bitmaps.h"

// Pin definitions
#define LED_PIN 5         // LED on GPIO 5
#define BUTTON_PIN 1      // Active-high button on GPIO 1
#define BUZZER_PIN 0      // Buzzer on GPIO 0
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CS_PIN 7          // CS (SS) on GPIO 7
#define DIN_PIN 6         // DIN (MOSI) on GPIO 6
#define CLK_PIN 4         // CLK (SCK) on GPIO 4

// Timing constants
const unsigned long blinkDuration = 200;
const unsigned long blinkInterval = 1000;
const unsigned long rapidBlinkInterval = 100;
const unsigned long setupDisplayDuration = 1000;
const unsigned long letsPlayScrollDuration = 5000;
const unsigned long longPressThreshold = 2000;
const unsigned long debounceDelay = 50;
const unsigned long printInterval = 500;
const unsigned long scrollDisplayDuration = 10000;
const int analogThreshold = 3000;
const uint8_t scrollSpeed = 100;

// MAX7219 variable
MD_MAX72XX M = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Draw bitmap
void drawFromBitmap(const uint8_t* bitmap) {
  M.clear();
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if ((bitmap[i] >> (7 - j)) & 1) {
        M.setPoint(i, j, true);
      }
    }
  }
  Serial.println("Candy bitmap drawn on MAX7219");
}

// MD_Parola variable
MD_Parola parola = MD_Parola(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
bool displayScroll = false;
unsigned long scrollStartTime = 0;
int selectedCharacterNumber = 0;

// LCD variables
const char* textLine1 = "Press Red Button";
const char* textLine2 = "For ? Candies";

// LED variables
unsigned long lastBlink = 0;
bool ledState = false;

// Button variables
bool lastButtonState = false;
unsigned long lastStateChangeTime = 0;
unsigned long buttonPressStartTime = 0;
unsigned long lastPrintTime = 0;
bool isButtonPressed = false;

// Buzzer variables
bool isBuzzerActive = false;
int buzzerNoteIndex = 0;
unsigned long buzzerNoteStartTime = 0;
int* currentMelody = nullptr;
int* currentNoteDurations = nullptr;
int currentMelodyLength = 0;

// Initialize LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Buzzer control function
void updateBuzzer() {
  unsigned long currentMillis = millis();
  if (isBuzzerActive) {
    int noteDuration = 1000 / currentNoteDurations[buzzerNoteIndex];
    if (currentMillis - buzzerNoteStartTime >= noteDuration) {
      buzzerNoteIndex++;
      if (buzzerNoteIndex < currentMelodyLength) {
        digitalWrite(BUZZER_PIN, LOW);
        tone(BUZZER_PIN, currentMelody[buzzerNoteIndex]);
        buzzerNoteStartTime = currentMillis;
        Serial.print("Buzzer playing note ");
        Serial.println(buzzerNoteIndex);
      } else {
        noTone(BUZZER_PIN);
        pinMode(BUZZER_PIN, INPUT);
        digitalWrite(BUZZER_PIN, LOW);
        isBuzzerActive = false;
        Serial.println("Buzzer stopped");
      }
    }
  } else {
    noTone(BUZZER_PIN);
    pinMode(BUZZER_PIN, INPUT);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000) { /* Wait */ }
  Serial.println("LED, LCD, Button, Buzzer, MAX7219 Sketch - ESP32-C3 Super Mini");
  Serial.println("Button: GPIO 1 (active-high, 10k pull-down)");
  Serial.println("Buzzer: GPIO 0 (click: E5,G5 16th notes; melody: C4,C4,G3,G3,A3,A3 quarter notes)");
  Serial.println("MAX7219: DIN=GPIO 6, CS=GPIO 7, CLK=GPIO 4 (candy bitmap default, scroll 'Let's Play' 2s in setup, scroll character 10s)");
  Serial.println("LCD Line 1: Static 'Press Red Button'");
  Serial.println("LCD Line 2: Static 'For ? Candies'");
  Serial.println("LCD: 'System Ready' for 1s in setup");
  Serial.println("Using analogRead(): >3000 = HIGH, <=3000 = LOW");
  Serial.println("--- Starting ---");

  randomSeed(analogRead(0));

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Initializing");

  SPI.begin();
  M.begin();
  Serial.println("MD_MAX72XX initialized");
  M.control(MD_MAX72XX::SHUTDOWN, 0);
  M.control(MD_MAX72XX::INTENSITY, 15);
  M.control(MD_MAX72XX::TEST, 0);
  M.clear();
  delay(100);
  Serial.println("Testing MAX7219 with single dot...");
  M.setPoint(0, 0, true);
  delay(1000);
  M.clear();
  Serial.println("Displaying static candy bitmap...");
  drawFromBitmap(candyBitmap);

  parola.begin();
  parola.setIntensity(15);
  parola.displayShutdown(true);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
  pinMode(BUZZER_PIN, INPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Buzzer pin initialized to LOW");

  unsigned long startTime = millis();
  while (millis() - startTime < 1000) {
    digitalWrite(LED_PIN, HIGH);
    delay(rapidBlinkInterval);
    digitalWrite(LED_PIN, LOW);
    delay(rapidBlinkInterval);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  delay(setupDisplayDuration);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(textLine1);
  lcd.setCursor(0, 1);
  lcd.print(textLine2);

  Serial.println("Starting 'Let's Play' scroll on MAX7219...");
  M.control(MD_MAX72XX::SHUTDOWN, 1);
  parola.displayShutdown(false);
  parola.displayClear();
  parola.displayText("Let's Play", PA_CENTER, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  startTime = millis();
  while (millis() - startTime < letsPlayScrollDuration) {
    if (parola.displayAnimate()) {
      parola.displayReset();
    }
  }
  Serial.println("Reverting to static candy bitmap...");
  parola.displayShutdown(true);
  M.control(MD_MAX72XX::SHUTDOWN, 0);
  drawFromBitmap(candyBitmap);
}

void loop() {
  unsigned long currentMillis = millis();

  updateBuzzer();

  if (currentMillis - lastBlink >= (ledState ? blinkDuration : blinkInterval - blinkDuration)) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    lastBlink = currentMillis;
  }

  int analogValue = analogRead(BUTTON_PIN);
  bool currentButtonState = analogValue > analogThreshold;

  if (currentMillis - lastPrintTime >= printInterval) {
    Serial.print("Analog Read: ");
    Serial.print(analogValue);
    Serial.print(", Button State: ");
    Serial.print(currentButtonState ? "HIGH" : "LOW");
    Serial.print(", isButtonPressed: ");
    Serial.print(isButtonPressed ? "Pressed" : "Released");
    Serial.print(", displayScroll: ");
    Serial.print(displayScroll ? "True" : "False");
    Serial.print(", isBuzzerActive: ");
    Serial.println(isBuzzerActive ? "Active" : "Inactive");
    lastPrintTime = currentMillis;
  }

  if (currentButtonState != lastButtonState && currentMillis - lastStateChangeTime >= debounceDelay) {
    lastStateChangeTime = currentMillis;
    lastButtonState = currentButtonState;
    if (currentButtonState && !isButtonPressed) {
      isButtonPressed = true;
      buttonPressStartTime = currentMillis;
      Serial.print("Button Pressed, Analog Value: ");
      Serial.println(analogValue);
      if (isBuzzerActive) {
        noTone(BUZZER_PIN);
        pinMode(BUZZER_PIN, INPUT);
        digitalWrite(BUZZER_PIN, LOW);
        Serial.println("Buzzer interrupted for new sound");
      }
      buzzerNoteIndex = 0;
      currentMelody = clickMelody;
      currentNoteDurations = clickNoteDurations;
      currentMelodyLength = 2;
      digitalWrite(BUZZER_PIN, LOW);
      tone(BUZZER_PIN, currentMelody[buzzerNoteIndex]);
      buzzerNoteStartTime = currentMillis;
      isBuzzerActive = true;
      Serial.println("Buzzer started: Click sound");
      if (!displayScroll) {
        displayScroll = true;
        scrollStartTime = currentMillis;
        selectedCharacterNumber = random(1, 501);
        const char* text = characters[selectedCharacterNumber-1].name;
        if (text && strlen(text) > 0) {
          Serial.print("Starting scroll: '");
          Serial.print(text);
          Serial.println("' on MAX7219...");
          M.control(MD_MAX72XX::SHUTDOWN, 1);
          parola.displayShutdown(false);
          parola.displayClear();
          parola.displayText(text, PA_CENTER, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
          if (!parola.displayAnimate()) {
            Serial.println("Warning: Parola animation failed to start");
            displayScroll = false;
            parola.displayShutdown(true);
            M.control(MD_MAX72XX::SHUTDOWN, 0);
            drawFromBitmap(candyBitmap);
          }
        } else {
          Serial.println("Error: Invalid character name");
          displayScroll = false;
          drawFromBitmap(candyBitmap);
        }
      }
    } else if (!currentButtonState && isButtonPressed) {
      isButtonPressed = false;
      unsigned long pressDuration = currentMillis - buttonPressStartTime;
      Serial.print("Button Released, Duration: ");
      Serial.print(pressDuration);
      Serial.println("ms");
      if (pressDuration >= longPressThreshold) {
        Serial.println("Long Press Detected");
        if (isBuzzerActive) {
          noTone(BUZZER_PIN);
          pinMode(BUZZER_PIN, INPUT);
          digitalWrite(BUZZER_PIN, LOW);
          Serial.println("Buzzer interrupted for new sound");
        }
        buzzerNoteIndex = 0;
        currentMelody = melody;
        currentNoteDurations = noteDurations;
        currentMelodyLength = 6;
        digitalWrite(BUZZER_PIN, LOW);
        tone(BUZZER_PIN, currentMelody[buzzerNoteIndex]);
        buzzerNoteStartTime = currentMillis;
        isBuzzerActive = true;
        Serial.println("Buzzer started: Melody");
        if (!displayScroll) {
          displayScroll = true;
          scrollStartTime = currentMillis;
          selectedCharacterNumber = random(1, 501);
          const char* text = characters[selectedCharacterNumber-1].name;
          if (text && strlen(text) > 0) {
            Serial.print("Starting scroll: '");
            Serial.print(text);
            Serial.println("' on MAX7219...");
            M.control(MD_MAX72XX::SHUTDOWN, 1);
            parola.displayShutdown(false);
            parola.displayClear();
            parola.displayText(text, PA_CENTER, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
            if (!parola.displayAnimate()) {
              Serial.println("Warning: Parola animation failed to start");
              displayScroll = false;
              parola.displayShutdown(true);
              M.control(MD_MAX72XX::SHUTDOWN, 0);
              drawFromBitmap(candyBitmap);
            }
          } else {
            Serial.println("Error: Invalid character name");
            displayScroll = false;
            drawFromBitmap(candyBitmap);
          }
        }
      } else {
        Serial.println("Short Press Detected");
      }
    }
  }

  if (isButtonPressed && currentButtonState && currentMillis - buttonPressStartTime >= longPressThreshold && !displayScroll) {
    Serial.println("Long Press Detected (During Hold)");
    if (isBuzzerActive) {
      noTone(BUZZER_PIN);
      pinMode(BUZZER_PIN, INPUT);
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("Buzzer interrupted for new sound");
    }
    buzzerNoteIndex = 0;
    currentMelody = melody;
    currentNoteDurations = noteDurations;
    currentMelodyLength = 6;
    digitalWrite(BUZZER_PIN, LOW);
    tone(BUZZER_PIN, currentMelody[buzzerNoteIndex]);
    buzzerNoteStartTime = currentMillis;
    isBuzzerActive = true;
    Serial.println("Buzzer started: Melody");
    displayScroll = true;
    scrollStartTime = currentMillis;
    selectedCharacterNumber = random(1, 501);
    const char* text = characters[selectedCharacterNumber-1].name;
    if (text && strlen(text) > 0) {
      Serial.print("Starting scroll: '");
      Serial.print(text);
      Serial.println("' on MAX7219...");
      M.control(MD_MAX72XX::SHUTDOWN, 1);
      parola.displayShutdown(false);
      parola.displayClear();
      parola.displayText(text, PA_CENTER, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
      if (!parola.displayAnimate()) {
        Serial.println("Warning: Parola animation failed to start");
        displayScroll = false;
        parola.displayShutdown(true);
        M.control(MD_MAX72XX::SHUTDOWN, 0);
        drawFromBitmap(candyBitmap);
      }
    } else {
      Serial.println("Error: Invalid character name");
      displayScroll = false;
      drawFromBitmap(candyBitmap);
    }
  }

  if (displayScroll) {
    if (parola.displayAnimate()) {
      parola.displayReset();
      Serial.println("Scroll animation updated");
    }
    if (currentMillis - scrollStartTime >= scrollDisplayDuration) {
      displayScroll = false;
      Serial.println("Reverting to static candy bitmap...");
      parola.displayShutdown(true);
      M.control(MD_MAX72XX::SHUTDOWN, 0);
      drawFromBitmap(candyBitmap);
    }
  } else {
    M.control(MD_MAX72XX::SHUTDOWN, 0);
    drawFromBitmap(candyBitmap);
  }
}