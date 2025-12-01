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
// Encoder
#define ENCODER_CLK_PIN 21 // Encoder CLK
#define ENCODER_DT_PIN 20  // Encoder DT
#define ENCODER_SW_PIN 10  // Encoder SW

// Timing constants
const unsigned long blinkDuration = 200;
const unsigned long blinkInterval = 1000;
const unsigned long rapidBlinkInterval = 100;
const unsigned long setupDisplayDuration = 1000;
const unsigned long letsPlayScrollDuration = 5000;
const unsigned long longPressThreshold = 2000;
const unsigned long debounceDelay = 50;
const unsigned long printInterval = 5000;
const unsigned long scrollDisplayDuration = 10000;
const unsigned long numberDisplayDuration = 2000; // 2s for picture bitmap
const int analogThreshold = 3000;
const uint8_t scrollSpeed = 100;

// Brightness variable (0-15, encoder-controlled)
int currentBrightness = 8;  // Start at mid-dim

// Probabilities for random outcome (Candy, Ring, Star)
const int prob1 = 65; // 65% for Candy
const int prob2 = 30; // 25% for Ring
const int prob3 = 5; // 10% for Star

// MAX7219 variable
MD_MAX72XX M = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// MD_Parola variable
MD_Parola parola = MD_Parola(HARDWARE_TYPE, DIN_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
bool displayScroll = false;
unsigned long scrollStartTime = 0;
int selectedCharacterNumber = 0;

// Bitmap selection (fixed to candy default, no encoder switching)
const uint8_t* currentBitmap = candyBitmap; // Default to candy
const char* currentBitmapName = "candy";

// LCD variables
const char* textLine1 = "Press Red Button";
const char* textLine2 = "Candy or LED Ring";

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

// Encoder variables
int lastEncoderCLKState = 0;
int encoderPos = 0;  // For step sensitivity
unsigned long lastEncoderTime = 0;

// Picture display variables
bool displayPicture = false;
unsigned long pictureDisplayStartTime = 0;
const uint8_t* pictureBitmap = nullptr;
const char* pictureBitmapName = nullptr;

// Initialize LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Function to update brightness on both M and Parola
void updateBrightness() {
  M.control(MD_MAX72XX::INTENSITY, currentBrightness);
  parola.setIntensity(currentBrightness);
  Serial.print("Brightness set to: ");
  Serial.println(currentBrightness);
}

// Function to light all LEDs on screen (full bright idle)
void allOnScreen() {
  M.clear();
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      M.setPoint(i, j, true);
    }
  }
  Serial.println("All lights on screen");
}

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

// Draw bitmap with name for Serial output
void drawFromBitmap(const uint8_t* bitmap, const char* bitmapName) {
  M.clear();
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if ((bitmap[i] >> (7 - j)) & 1) {
        M.setPoint(i, 7-j, true);
      }
    }
  }
  Serial.print("Displaying ");
  Serial.print(bitmapName);
  Serial.println(" on MAX7219");
}

// Select random outcome with probabilities
int selectRandomOutcome() {
  int randNum = random(100);
  if (randNum < prob1) {
    return 1; // 65% Candy
  } else if (randNum < prob1 + prob2) {
    return 2; // 25% Ring
  } else {
    return 3; // 10% Star
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000) { /* Wait */ }
  Serial.println("LED, LCD, Button, Buzzer, MAX7219, Encoder Sketch - ESP32-C3 Super Mini");
  Serial.println("Button: GPIO 1 (active-high, 10k pull-down)");
  Serial.println("Buzzer: GPIO 0 (click: E5,G5 16th notes; melody: C4,C4,G3,G3,A3,A3 quarter notes)");
  Serial.println("MAX7219: DIN=GPIO 6, CS=GPIO 7, CLK=GPIO 4 (scroll 'Let's Play' 5s in setup, random Candy/Ring/Star then scroll character 10s, FULL BRIGHT IDLE SCREEN)");
  Serial.println("LCD Line 1: Static 'Press Red Button'");
  Serial.println("LCD Line 2: Static 'For ? Treats!'");
  Serial.println("LCD: 'System Ready' for 1s in setup");
  Serial.println("Encoder: CLK=GPIO 21, DT=GPIO 20, SW=GPIO 10 (dimmer only: clockwise=brighter, counterclockwise=dimmer, 0-15 levels)");
  Serial.println("LED: GPIO 5 (blink 200ms on, 800ms off)");
  Serial.println("Using analogRead(): >3000 = HIGH, <=3000 = LOW");
  Serial.println("Random outcome probabilities: Candy=65%, Ring=25%, Star=10%");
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
  updateBrightness();  // Initial brightness
  M.control(MD_MAX72XX::TEST, 0);
  M.clear();
  delay(100);
  Serial.println("Testing MAX7219 with single dot...");
  M.setPoint(0, 0, true);
  delay(1000);
  M.clear();
  Serial.println("Setup complete - entering full bright idle screen...");

  parola.begin();
  parola.setIntensity(currentBrightness);  // Initial for Parola
  parola.displayShutdown(true);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
  pinMode(BUZZER_PIN, INPUT);
  pinMode(ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(ENCODER_DT_PIN, INPUT_PULLUP);
  pinMode(ENCODER_SW_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Buzzer pin initialized to LOW");

  // Initialize encoder state
  lastEncoderCLKState = digitalRead(ENCODER_CLK_PIN);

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
      Serial.println("Scroll animation updated in setup");
    }
  }
  Serial.println("Setup scroll done - reverting to full bright idle screen...");
  parola.displayShutdown(true);
  M.control(MD_MAX72XX::SHUTDOWN, 0);
  allOnScreen();  // Full lights after setup
}

void loop() {
  unsigned long currentMillis = millis();

  updateBuzzer();

  // LED blinking
  if (currentMillis - lastBlink >= (ledState ? blinkDuration : blinkInterval - blinkDuration)) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    lastBlink = currentMillis;
  }

  // Button handling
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
    Serial.print(", displayPicture: ");
    Serial.print(displayPicture ? "True" : "False");
    Serial.print(", isBuzzerActive: ");
    Serial.print(isBuzzerActive ? "Active" : "Inactive");
    Serial.print(", Brightness: ");
    Serial.print(currentBrightness);
    Serial.println();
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
        displayPicture = true;
        pictureDisplayStartTime = currentMillis;
        int selectedOutcome = selectRandomOutcome();
        switch (selectedOutcome) {
          case 1:
            pictureBitmap = candyBitmap;
            pictureBitmapName = "Candy";
            break;
          case 2:
            pictureBitmap = ringBitmap;
            pictureBitmapName = "Ring";
            break;
          case 3:
            pictureBitmap = starBitmap;
            pictureBitmapName = "Star";
            break;
        }
        Serial.print("Selected outcome: ");
        Serial.println(pictureBitmapName);
        drawFromBitmap(pictureBitmap, pictureBitmapName);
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
          displayPicture = true;
          pictureDisplayStartTime = currentMillis;
          int selectedOutcome = selectRandomOutcome();
          switch (selectedOutcome) {
            case 1:
              pictureBitmap = candyBitmap;
              pictureBitmapName = "Candy";
              break;
            case 2:
              pictureBitmap = ringBitmap;
              pictureBitmapName = "Ring";
              break;
            case 3:
              pictureBitmap = starBitmap;
              pictureBitmapName = "Star";
              break;
          }
          Serial.print("Selected outcome: ");
          Serial.println(pictureBitmapName);
          drawFromBitmap(pictureBitmap, pictureBitmapName);
        }
      } else {
        Serial.println("Short Press Detected");
      }
    }
  }

  // Encoder handling (dimmer only: clockwise=brighter, counterclockwise=dimmer)
  int currentEncoderCLKState = digitalRead(ENCODER_CLK_PIN);
  if (currentEncoderCLKState != lastEncoderCLKState && (currentMillis - lastEncoderTime > 5)) {  // 5ms debounce
    lastEncoderTime = currentMillis;
    int currentEncoderDTState = digitalRead(ENCODER_DT_PIN);
    Serial.print("Encoder CLK: ");
    Serial.print(currentEncoderCLKState ? "HIGH" : "LOW");
    Serial.print(", DT: ");
    Serial.println(currentEncoderDTState ? "HIGH" : "LOW");
    if (currentEncoderDTState != currentEncoderCLKState) {
      // Clockwise: Increase brightness
      encoderPos++;
      if (encoderPos % 4 == 0) {  // Every 4 steps for sensitivity
        if (currentBrightness < 15) {
          currentBrightness++;
          updateBrightness();
          // Re-apply full on if idle
          if (!displayScroll && !displayPicture) {
            allOnScreen();
          }
        }
      }
    } else {
      // Counterclockwise: Decrease brightness
      encoderPos--;
      if (encoderPos % 4 == 0) {
        if (currentBrightness > 0) {
          currentBrightness--;
          updateBrightness();
          // Re-apply full on if idle
          if (!displayScroll && !displayPicture) {
            allOnScreen();
          }
        }
      }
    }
    lastEncoderCLKState = currentEncoderCLKState;
  }

  // Picture display handling
  if (displayPicture) {
    if (currentMillis - pictureDisplayStartTime >= numberDisplayDuration) {
      displayPicture = false;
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
          allOnScreen();  // Full on error
        }
      } else {
        Serial.println("Error: Invalid character name");
        displayScroll = false;
        allOnScreen();  // Full on error
      }
    }
  }

  // Scroll handling
  if (displayScroll) {
    if (parola.displayAnimate()) {
      parola.displayReset();
      Serial.println("Scroll animation updated");
    }
    if (currentMillis - scrollStartTime >= scrollDisplayDuration) {
      displayScroll = false;
      Serial.println("Scroll done - reverting to full bright idle screen...");
      parola.displayShutdown(true);
      M.control(MD_MAX72XX::SHUTDOWN, 0);
      allOnScreen();  // Full lights
    }
  } else if (!displayPicture) {
    // Idle: Ensure full lights on
    M.control(MD_MAX72XX::SHUTDOWN, 0);
    allOnScreen();
    // Serial.println("Idle: All lights on");  // Uncomment for spam
  }
}