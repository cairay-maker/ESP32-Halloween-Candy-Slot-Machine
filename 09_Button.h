//cpp
// Minimal button test sketch for ESP32-C3 Super Mini
// Button on GPIO 3 (active-high): Uses analogRead() for button state (>3000 = HIGH, <=3000 = LOW)
// Prints raw digital (HIGH/LOW), raw analog (0–4095), computed state (HIGH/LOW), and voltage
// Uses millis() for non-blocking timing, prints every 100ms
// Tests GPIO 3 (try GPIO 2 if issues persist)

#define BUTTON_PIN 3      // Active-high button on GPIO 3
const unsigned long printInterval = 100; // Interval for prints in ms
const int analogThreshold = 3000; // Threshold for HIGH (>3000) vs LOW (<=3000)
unsigned long lastPrintTime = 0; // Last time values were printed

void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);
  while (!Serial && millis() < 2000) { /* Wait for Serial */ }
  Serial.println("Minimal Button Test Sketch - ESP32-C3 Super Mini");
  Serial.println("Button: GPIO 3 (active-high, 10k pull-down)");
  Serial.println("Using analogRead(): >3000 (~2.44V) = HIGH, <=3000 = LOW");
  Serial.println("Expected: Analog ~4095 (3.3V, HIGH) when pressed, ~0 (0V, LOW) when not pressed");
  Serial.println("Printing: Digital Read (HIGH/LOW), Analog Read (0–4095), Computed State (HIGH/LOW), Voltage (~0–3.3V)");
  Serial.println("--- Starting ---");

  // Initialize button pin
  pinMode(BUTTON_PIN, INPUT); // Active-high, external 10k pull-down
}

void loop() {
  unsigned long currentMillis = millis();

  // Print values every 100ms
  if (currentMillis - lastPrintTime >= printInterval) {
    int digitalState = digitalRead(BUTTON_PIN); // Raw digital read (HIGH/LOW, for reference)
    int analogValue = analogRead(BUTTON_PIN); // Raw analog read (0–4095)
    bool computedState = analogValue > analogThreshold; // HIGH if >3000, LOW otherwise
    float voltage = analogValue * (3.3 / 4095.0); // Convert to voltage (~0–3.3V)

    Serial.print("Digital Read: ");
    Serial.print(digitalState == HIGH ? "HIGH" : "LOW");
    Serial.print(", Analog Read: ");
    Serial.print(analogValue);
    Serial.print(", Computed State: ");
    Serial.print(computedState ? "HIGH" : "LOW");
    Serial.print(", Voltage: ");
    Serial.print(voltage, 2); // 2 decimal places
    Serial.println("V");

    lastPrintTime = currentMillis;
  }
}
//