/*
  ESP32-C3 SuperMini Built-in LED Blink and I2C Multiplexer Setup
  
  This sketch demonstrates two key functions:
  1. Blinking the built-in LED on the ESP32-C3 SuperMini (connected to GPIO8).
  2. Initializing the I2C bus and scanning for devices connected to a TCA9548A multiplexer and the main bus.

  The ESP32-C3 allows you to choose your own I2C pins, unlike some boards.
  For this example, we will use GPIO5 as SDA and GPIO6 as SCL.
*/

#include <Wire.h> // Include the I2C library for communication

// Define the pin numbers for the built-in LED and the I2C bus.
const int ledPin = 0;
const int sdaPin = 8;
const int sclPin = 9;

// Define the I2C address of the multiplexer. The default address for a TCA9548A is 0x70.
#define TCA9548A_ADDRESS 0x70

// Function to select a specific channel on the TCA9548A multiplexer.
void tcaselect(uint8_t i) {
  // Return if the channel number is out of the 0-7 range
  if (i > 7) {
    return;
  }
  
  // Begin transmission to the multiplexer's address
  Wire.beginTransmission(TCA9548A_ADDRESS);
  // Write a byte to select the channel. The format is a bit shift (1 << i).
  // This turns on the bit corresponding to the channel number.
  Wire.write(1 << i);
  // End the transmission
  Wire.endTransmission();  
}

// Function to scan for I2C devices on the main bus.
void i2c_scanner_mainbus() {
  byte error, address;
  int nDevices;
  Serial.println("Scanning main I2C bus...");
  Serial.println("------------------------------------");
  
  nDevices = 0;
  // Scan all possible I2C addresses (from 1 to 127) on the main bus.
  for (address = 1; address < 127; address++ ) {
    // Begin transmission to the current address to check for a response.
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    
    // Check the error code. A return value of 0 means a device was found.
    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
      nDevices++;
    } else if (error == 4) {
      // Handle an unknown error.
      Serial.print("Unknown error at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }
  }
  
  // Report if no devices were found on the main bus.
  if (nDevices == 0) {
    Serial.println("No I2C devices found on main bus.");
  }
  Serial.println("------------------------------------");
  Serial.println(); // Add a blank line for readability.
}

// Function to scan for I2C devices on all channels of a TCA9548A multiplexer.
void i2c_scanner_multiplexer() {
  byte error, address;
  int nDevices;

  Serial.println("Scanning I2C multiplexer channels...");
  Serial.println("------------------------------------");

  // Loop through each of the 8 channels on the multiplexer.
  for (uint8_t t=0; t<8; t++) {
    // Select the current channel
    tcaselect(t);
    
    // Print the channel being scanned
    Serial.print("Scanning channel ");
    Serial.print(t);
    Serial.print(": ");
    
    // Reset the device count for this channel
    nDevices = 0;
    
    // Scan all possible I2C addresses on the current channel.
    for (address = 1; address < 127; address++ ) {
      // Do not scan the multiplexer's own address on its channels.
      if (address == TCA9548A_ADDRESS) {
        continue;
      }
      
      // We create a test connection to see if any device responds to the address.
      Wire.beginTransmission(address);
      error = Wire.endTransmission();
      
      // If a device acknowledges the address, it means it's present.
      if (error == 0) {
        Serial.print("I2C device found at address 0x");
        if (address < 16) {
          Serial.print("0");
        }
        Serial.println(address, HEX);
        nDevices++;
      } else if (error == 4) {
        // An unknown error can sometimes occur if a channel is empty
        Serial.println("Unknown error");
      }
    }
    
    // If no devices were found on this channel
    if (nDevices == 0) {
      Serial.println("No I2C devices found on this channel.");
    }
    Serial.println(); // Add a blank line for readability
  }
  
  Serial.println("------------------------------------");
  Serial.println("Multiplexer scan complete.");
  Serial.println();
}

// The setup() function runs once when you press reset or power the board.
void setup() {
  // Initialize the Serial Monitor for debugging and status messages.
  Serial.begin(115200);
  Serial.println("Starting up...");
  
  // Initialize the LED pin as an output.
  pinMode(ledPin, OUTPUT);

  // Initialize the I2C bus with our chosen SDA and SCL pins.
  Wire.begin(sdaPin, sclPin);
  Serial.println("I2C bus initialized.");
  
  // Run a quick startup scan of both busses.
  i2c_scanner_mainbus();
  i2c_scanner_multiplexer();
}

// The loop() function runs over and over again forever.
void loop() {
  // === LED Blink Code ===
  // Turn the LED ON by writing a LOW value to the pin.
  digitalWrite(ledPin, LOW);
  Serial.println("LED is ON");
  
  // Wait for 1 second (1000 milliseconds).
  delay(1000);
  
  // Turn the LED OFF by writing a HIGH value to the pin.
  digitalWrite(ledPin, HIGH);
  Serial.println("LED is OFF");
  
  // Wait for another 1 second.
  delay(1000);
  
  // === I2C Scanners ===
  // Run the multiplexer and main bus scanners in the loop to see real-time results.
  i2c_scanner_mainbus();
  i2c_scanner_multiplexer();
}