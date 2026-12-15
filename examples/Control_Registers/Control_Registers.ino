/*
  Max7219 Control Registers

  Demonstrates the MAX7219 control registers and runtime SPI clock changes:
  intensity, scan limit, display test, decode mode, shutdown, and clock speed.

  Hardware (single 8x8 MAX7219 module):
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
const uint8_t MODULES = 1;

// 1 MHz SPI, CS pin 4, one module
Max7219 max7219IC(1000000, CS, MODULES);

// Checkerboard test pattern
uint8_t checker[8] = {
  0b10101010,
  0b01010101,
  0b10101010,
  0b01010101,
  0b10101010,
  0b01010101,
  0b10101010,
  0b01010101
};

void show_pattern()
{
  max7219IC.write_all_digits(0, 0, checker);
}

void setup()
{
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);   // CS idles high

  Serial.begin(115200);
  SPI.begin();              // XIAO ESP32S3: SPI.begin(7, 8, 9, 4);

  // -----------------------------------------------------------------
  // Clock speed
  // -----------------------------------------------------------------
  Serial.println("SPI clock: 1 MHz");
  max7219IC.set_clock_speed(1000000);

  // -----------------------------------------------------------------
  // Init: normal operation, test off, no decode, scan all, intensity 6
  // -----------------------------------------------------------------
  max7219IC.init(false, false, DecodeMode::None, 7, 6);
  show_pattern();
  delay(1000);

  // -----------------------------------------------------------------
  // Intensity: 0 = minimum, 15 = maximum
  // -----------------------------------------------------------------
  Serial.println("Intensity: 0");
  max7219IC.set_intensity(0, 0, 0);
  delay(500);

  Serial.println("Intensity: 15");
  max7219IC.set_intensity(0, 0, 15);
  delay(500);

  Serial.println("Intensity: 8");
  max7219IC.set_intensity(0, 0, 8);
  delay(500);

  // -----------------------------------------------------------------
  // Scan limit: 3 = show only digits/rows 0..3, 7 = all 8
  // -----------------------------------------------------------------
  Serial.println("Scan limit: 3");
  max7219IC.set_scan_limit(0, 0, 3);
  delay(1000);

  Serial.println("Scan limit: 7");
  max7219IC.set_scan_limit(0, 0, 7);
  delay(500);

  // -----------------------------------------------------------------
  // Display test: all LEDs on, then back to normal
  // -----------------------------------------------------------------
  Serial.println("Display test: ON");
  max7219IC.display_test(0, 0, true);
  delay(1000);

  Serial.println("Display test: OFF");
  max7219IC.display_test(0, 0, false);
  delay(500);

  // -----------------------------------------------------------------
  // Decode mode
  // For an 8x8 matrix keep DecodeMode::None.
  // For a 7-segment display use DecodeMode::All and write digit codes.
  // -----------------------------------------------------------------
  Serial.println("Decode mode: None");
  max7219IC.set_decode_mode(0, 0, DecodeMode::None);

  // -----------------------------------------------------------------
  // Shutdown: true = blank, false = normal operation
  // -----------------------------------------------------------------
  Serial.println("Shutdown: ON");
  max7219IC.shutdown(0, 0, true);
  delay(1000);

  Serial.println("Shutdown: OFF");
  max7219IC.shutdown(0, 0, false);
  delay(500);

  // -----------------------------------------------------------------
  // Clock speed: 4 MHz, then 10 MHz, then back to 1 MHz
  // 10 MHz may be unreliable on a breadboard with long wires.
  // -----------------------------------------------------------------
  Serial.println("SPI clock: 4 MHz");
  max7219IC.set_clock_speed(4000000);
  show_pattern();
  delay(1000);

  Serial.println("SPI clock: 10 MHz");
  max7219IC.set_clock_speed(10000000);
  show_pattern();
  delay(1000);

  Serial.println("SPI clock: 1 MHz");
  max7219IC.set_clock_speed(1000000);
  show_pattern();
  delay(500);

  Serial.println("Done");
}

void loop()
{
  // Static test; nothing to do here.
}
