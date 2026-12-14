/*
  Max7219 Heart

  Draws a heart on a single 8x8 MAX7219 LED matrix.

  Hardware:
  - MAX7219 V+  -> 5V
  - MAX7219 GND -> GND
  - MAX7219 DIN -> board MOSI
  - MAX7219 CS  -> pin 4
  - MAX7219 CLK -> board SCK

  XIAO ESP32S3: DIN=GPIO9, CLK=GPIO7, CS=GPIO4.
  Arduino Nano: DIN=D11, CLK=D13, CS=D4.

  This example code is in the public domain.
*/

#include <Arduino.h>
#include <SPI.h>
#include <Max7219.h>

const uint8_t CS = 4;

// 1 MHz SPI, CS pin 4, one MAX7219 module
Max7219 max7(1000000, CS, 1);

// 8 rows of 8 pixels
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

  max7.init(false, false, DecodeMode::None, 7, 8);
  max7.clear_all_digits(0, 0);
  max7.write_all_digits(0, 0, heart);
}

void loop()
{
  // static image
}