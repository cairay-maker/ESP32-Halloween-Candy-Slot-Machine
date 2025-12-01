//00Notes.h
ESP32C3 Dev Module 
COM16

//Reflash Memory
esptool --chip esp32 --port COM16 --baud 115200 erase-flash

//ESP32-C3-Super Mini Pinout - Can define its own SDA and SCL. Built-in LED = 8
***************************
*Left            Right:   *
***************************
*5 A5 MISO       5V       *
*6    MOSI       GND      *
*7    SS         3V3      *
*8    SDA        4 A4 SCK *
*9    SCL        3 A3     *
*10              2 A2     *
*20   RX         1 A1     *
*21   TX         0 A0     *
***************************

//Connection
LED: GPIO 5
LCD (or Multiplexer): For your I2C device: 
  SDA → GPIO8 
  SCL → GPIO9
Max7219 LED 8x8 Display: 
  VCC → 5V
  GND → GND
  DIN → GPIO6 (Default SPI MOSI)
  CS → GPIO7 (Default SPI SS)
  CLK → GPIO4 (Default SPI SCK)
Press Button
  Output - GPIO 1
Buzzer 
  Output - GPIO 0
Encoder 
  CLK - GPI0 21
  DT - GPIO 20 
  SW - GPIO 10
GPIO2 - Alway 3.3V, avoid for now


//How to Fix the Serial Monitor
To enable the USB CDC On Boot option, follow these steps in the Arduino IDE:
Open the "Tools" menu.
Scroll down to the "USB CDC On Boot" option.
Click on it and select "Enabled" from the submenu.
Re-upload your sketch to the board.

//Set USB CDC on Boot to Disabled (enabling it can cause upload issues on some boards).

// button module: 1.95V when not pressed and 3.3V when pressed. 
This indicates your button module is active-high (outputs HIGH when pressed, unlike the active-low assumption in the previous sketch with INPUT_PULLUP).

