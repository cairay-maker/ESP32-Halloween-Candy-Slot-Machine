/*
  ESP32-C3 I2C Multiplexer and TCS34725 Color Sensor
  
  This sketch is based on your ESP32 WROOM code and has been adapted for the
  ESP32-C3 SuperMini. It uses the same robust sensor reading logic with the
  added functionality of the TCA9548A I2C multiplexer.

  Key Changes:
  - Pin definitions updated to GPIO5 (SDA) and GPIO6 (SCL) for the ESP32-C3.
  - Built-in LED pin changed to GPIO8.
  - Added code for the TCA9548A multiplexer to select channel 0 before communicating
    with the TCS34725 color sensor.
*/

#include <Wire.h> // I2C communication library
#include <Adafruit_TCS34725.h> // Library for the TCS34725 color sensor

// Define the I2C address of the multiplexer. The default address is 0x70.
#define TCA9548A_ADDRESS 0x70

// Pin definitions adapted for ESP32-C3 SuperMini
#define LED_PIN 0 // GPIO8 for the built-in LED
#define SDA_PIN 8         // GPIO5 as SDA
#define SCL_PIN 9         // GPIO6 as SCL

// TCS34725 sensor address
#define TCS34725_ADDR 0x29

// TCS34725 object (50ms integration time, 4x gain)
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

// Timing variables
unsigned long lastReadTime = 0;
const long READ_INTERVAL_MS = 500; // Read every 500ms

// Error tracking
unsigned long readCount = 0;
unsigned long nackCount = 0;

// Function to select a specific channel on the TCA9548A multiplexer.
void tcaselect(uint8_t i) {
  // Return if the channel number is out of the 0-7 range
  if (i > 7) {
    return;
  }
  
  // Begin transmission to the multiplexer's address
  Wire.beginTransmission(TCA9548A_ADDRESS);
  // Write a byte to select the channel.
  Wire.write(1 << i);
  // End the transmission
  Wire.endTransmission();  
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Turn on LED during setup
  Serial.begin(115200);
  delay(100);

  // Initialize I2C bus with specific pins and clock speed
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(10000); // 10kHz to reduce NACKs
  Serial.println("I2C initialized on GPIO5 (SDA), GPIO6 (SCL) at 10kHz");

  // Select channel 0 on the multiplexer before initializing the sensor
  Serial.println("Selecting multiplexer channel 0...");
  tcaselect(0);

  // Initialize TCS34725
  if (tcs.begin(TCS34725_ADDR)) {
    tcs.setInterrupt(true); // Disable LED
    Serial.println("TCS34725 initialized at 0x29 on channel 0");
  } else {
    Serial.println("ERROR: TCS34725 initialization failed. Check wiring and multiplexer channel.");
    // Blink LED to indicate error
    digitalWrite(LED_PIN, HIGH); delay(100); digitalWrite(LED_PIN, LOW);
  }

  digitalWrite(LED_PIN, LOW); // Turn off LED after setup
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = currentTime;
    
    // Select the correct multiplexer channel (channel 0) before reading
    tcaselect(0);

    digitalWrite(LED_PIN, HIGH); // Indicate sensor read

    // Read TCS34725
    uint16_t r, g, b, c;
    bool success = false;
    for (int attempt = 0; attempt < 3; attempt++) {
      tcs.setInterrupt(false); // Enable LED
      delay(100); // Wait for sensor to stabilize
      Wire.beginTransmission(TCS34725_ADDR);
      Wire.write(0x80 | 0x14); // Command register, RGBC data
      int error = Wire.endTransmission();
      if (error == 0) {
        tcs.getRawData(&r, &g, &b, &c);
        tcs.setInterrupt(true); // Disable LED
        if (c > 50) { // Adjusted for low light
          success = true;
          readCount++;
          Serial.print("TCS34725: R=");
          Serial.print(r); Serial.print(", G=");
          Serial.print(g); Serial.print(", B=");
          Serial.print(b); Serial.print(", C=");
          Serial.println(c);
          break;
        } else {
          nackCount++;
          Serial.print("ERROR: Invalid data from TCS34725 (C="); Serial.print(c);
          Serial.print(", attempt "); Serial.print(attempt + 1); Serial.println(")");
          // Blink LED to indicate error
          digitalWrite(LED_PIN, HIGH); delay(100); digitalWrite(LED_PIN, LOW);
        }
      } else {
        nackCount++;
        Serial.print("ERROR: I2C NACK during TCS34725 read (attempt "); Serial.print(attempt + 1);
        Serial.print("): I2C error code "); Serial.println(error);
        // Blink LED to indicate error
        digitalWrite(LED_PIN, HIGH); delay(100); digitalWrite(LED_PIN, LOW);
      }
      delay(100); // Wait before retry
    }
    if (!success) {
      Serial.println("ERROR: Failed to read TCS34725 after retries");
      digitalWrite(LED_PIN, HIGH); delay(100); digitalWrite(LED_PIN, LOW);
    }
    Serial.print("TCS34725: "); Serial.print(readCount); Serial.print(" successful reads, ");
    Serial.print(nackCount); Serial.print(" NACKs (");
    Serial.print((float)nackCount / (readCount + nackCount) * 100); Serial.println("% error rate)");

    digitalWrite(LED_PIN, LOW); // End sensor read
  }

  delay(10); // Prevent busy-waiting
}
