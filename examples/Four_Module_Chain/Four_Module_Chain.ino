/*
  Max7219 Chain

  Draws different images on four chained MAX7219 modules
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
Max7219 max7(1000000, CS, MODULES);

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

void setup()
{
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);   // CS idles high

  SPI.begin();              // XIAO ESP32S3: SPI.begin(7, 8, 9, 4);

  max7.init(false, false, DecodeMode::None, 7, 6);
  max7.clear_all_digits(0, MODULES - 1);

  // Write one image per module
  max7.write_all_digits(0, 0, face);
  max7.write_all_digits(1, 1, heart);
  max7.write_all_digits(2, 3, face);

  // Set different brightness per module
  max7.set_intensity(0, 0, 15);
  max7.set_intensity(1, 1, 8);
  max7.set_intensity(2, 3, 4);
}

void loop()
{
  // static images
}