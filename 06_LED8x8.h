/*
  ESP32-C3 Sketch for MAX7219 LED Matrix Test
  
  This sketch tests the functionality of a single MAX7219-based
  8x8 LED matrix display connected to an ESP32-C3 Super Mini.
  This version uses the MD_Parola and MD_MAX72XX libraries to create a
  scrolling text effect.

  The circuit:
  - VCC pin of MAX7219 to 5V on ESP32-C3
  - GND pin of MAX7219 to GND on ESP32-C3
  - DIN pin of MAX7219 to GPIO 6 (SPI MOSI)
  - CS pin of MAX7219 to GPIO 7 (SPI SS)
  - CLK pin of MAX7219 to GPIO 4 (SPI SCK)

  Note: The MAX7219 is a monochrome driver and cannot display RGB colors.

  Created by a large language model.
  Updated: August 23, 2025
*/

// Include necessary libraries for SPI communication and LED control.
// You will need to install the MD_MAX72XX and MD_Parola libraries from the Arduino Library Manager.
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Define the pins for the MAX7219.
// This is the default, unrotated hardware type.
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CS_PIN 7

// Create a MD_Parola object.
MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// The text message to be displayed.
const char* text_message = "HELLO";

// Variable to control the scroll speed. A higher number means a slower scroll.
int scrollSpeed = 200;

void setup() {
  // Initialize the primary Serial Monitor for debugging.
  Serial.begin(115200);
  Serial.println("Starting MAX7219 test sketch with MD_MAX72XX library...");

  // Initialize the MD_Parola library.
  P.begin();
  // Set the brightness to approximately 25% of the maximum (15).
  // 15 * 0.25 = 3.75, so we use 3.
  P.setIntensity(3); 

  // Display the text with the scrolling animation.
  // The parameters are: text_message, alignment, speed, pause, effectIn, effectOut
  // We use PA_SCROLL_LEFT for both entry and exit effects.
  P.displayText(text_message, PA_CENTER, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
}

void loop() {
  // The displayAnimate() function must be called continuously in the loop
  // to run the animation. It returns true when the animation is finished.
  if (P.displayAnimate()) {
    // When the animation is complete, reset the display to start it again.
    P.displayReset();
  }
}
