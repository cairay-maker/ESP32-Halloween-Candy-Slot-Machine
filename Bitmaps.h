#ifndef BITMAPS_H
#define BITMAPS_H

// Ring Bitmap (simple circle outline for LED ring theme)
const uint8_t ringBitmap[8] = {
  0b00111100,
  0b01111110,
  0b00111100,
  0b01000010,
  0b10000001,
  0b10000001,
  0b01000010,
  0b00111100
};

// Star Bitmap (5-point star for jackpot)
const uint8_t starBitmap[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

// Smiley bitmap
const uint8_t smileyBitmap[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

// Candy bitmap
const uint8_t candyBitmap[8] = {
  0x20, // 00100000
  0x60, // 01100000
  0xFC, // 11111100
  0x3C, // 00111100
  0x3C, // 00111100
  0x3F, // 00111111
  0x06, // 00000110
  0x04  // 00000100
};

// Number 1 bitmap
const uint8_t number1Bitmap[8] = {
  B00001000,
  B00011000,
  B00001000,
  B00001000,
  B00001000,
  B00001000,
  B00011100,
  B00000000
};

// Number 2 bitmap
const uint8_t number2Bitmap[8] = {
  0x3C, // 00111100
  0x42, // 01000010
  0x02, // 00000010
  0x04, // 00000100
  0x08, // 00001000
  0x10, // 00010000
  0x7E, // 01111110
  0x00  // 00000000
};

// Number 3 bitmap
const uint8_t number3Bitmap[8] = {
  0x3C, // 00111100
  0x42, // 01000010
  0x02, // 00000010
  0x1C, // 00011100
  0x02, // 00000010
  0x42, // 01000010
  0x3C, // 00111100
  0x00  // 00000000
};

#endif