/*
  Max7219 Chain

  Draws different images on four chained max7219 modules
  and sets a different brightness for each pair.

  Module 0 is the nearest/first module.
  Module 3 is the farthest/last module.

  This example code is in the public domain.
*/

#include <Arduino.h>
#include <SPI.h>
#include <Max7219.h>

const uint8_t CS = 4;
const uint8_t MODULES = 4;

// 1 MHz SPI, CS pin 4, four modules
Max7219 max7219IC(1000000, CS, MODULES);

uint8_t face[8] = {
  0b00111100,
  0b01000010,
  0b10100101,
  0b10000001,
  0b10100101,
  0b10011001,
  0b01000010,
  0b00111100
};

uint8_t heart[8] = {
  0b00000000,
  0b01100110,
  0b11111111,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100,
  0b00011000
};

uint8_t cat[8] = {
  0b00000000,
  0b01100000,
  0b10010010,
  0b10000011,
  0b01111100,
  0b01000100,
  0b10000010,
  0b00000000
};

 uint8_t blood[8] = {
  0b00010000,
  0b00001000,
  0b00011100,
  0b00111100,
  0b01011110,
  0b01001110,
  0b00100100,
  0b00011000
};

void setup()
{
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);   // CS idles high

  SPI.begin();              // XIAO ESP32S3: SPI.begin(7, 8, 9, 4);

  max7219IC.init(false, false, DecodeMode::None, 7, 6);

  // Write one image per module
  max7219IC.write_all_digits(0, 0, face);
  max7219IC.write_all_digits(1, 1, heart);
  max7219IC.write_all_digits(2, 2, cat);
  max7219IC.write_all_digits(3, 3, blood);

  // Set different brightness per module
  max7219IC.set_intensity(0, 0, 15);
  max7219IC.set_intensity(1, 1, 8);
  max7219IC.set_intensity(2, 2, 4);
  max7219IC.set_intensity(3, 3, 0);
}

void loop()
{
  // static images
}