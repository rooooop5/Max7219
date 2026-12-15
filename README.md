# Max7219Driver

A small MAX7219 driver for Arduino-compatible boards.

It is a **low-level driver**, not a graphics library: it exposes the chip's registers and raw 8-row bitmap writes, so you can build your own framebuffer, fonts, or animation layer on top.

- **Author:** Saswata Mondal
- **Version:** 1.1.0
- **License:** MIT 

---

## Features

- Single module or daisy-chained modules
- Broadcast writes to a range of modules
- Per-module / range register writes
- Raw 8x8 bitmap output (`write_all_digits`)
- Intensity, scan limit, shutdown, display test, and decode mode
- Hardware SPI through the Arduino `SPIClass`
- Configurable SPI clock in the constructor and at runtime (`set_clock_speed`)
- No dynamic allocation in the driver core
- Small code footprint

The driver does **not** include a framebuffer, fonts, rotation, or drawing primitives. This library is the translation of the 
MAX7219 datasheet in code.

---

## Supported hardware

- MAX7219
- Single 8x8 LED matrix modules
- 4-in-1 32x8 chains (or other chain lengths)
- Arduino AVR, ESP32, ESP32-S3, and other Arduino-compatible boards with hardware SPI
- 5V MAX7219 supply

---

## Installation

### Arduino IDE

1. Download or clone this repository.
2. Place the folder in your Arduino `libraries` directory, or use **Sketch → Include Library → Add .ZIP Library**.
3. Include the public header in your sketch:

```cpp
#include <Max7219.h>
```

### Manual / local sketch

If the library files are inside your sketch folder, include the path directly:

```cpp
#include "src/Max7219.h"
```

---

## Wiring

### XIAO ESP32S3

| MAX7219 | XIAO ESP32S3 |
|---|---|
| `V+` | 5V / VBUS |
| `GND` | GND |
| `DIN` | GPIO9 (D10 / SPI_MOSI) |
| `CS` | GPIO4 (D3) |
| `CLK` | GPIO7 (D8 / SPI_SCK) |

```cpp
SPI.begin(7, 8, 9, 4); // SCK, MISO, MOSI, SS
```

### Arduino Nano / Uno

| MAX7219 | Nano / Uno |
|---|---|
| `V+` | 5V |
| `GND` | GND |
| `DIN` | D11 (MOSI) |
| `CS` | D4 (or any free digital pin) |
| `CLK` | D13 (SCK) |

```cpp
SPI.begin();
```

For a chain, connect only the first module's input header. Connect `DOUT` of each module to `DIN` of the next, and share `V+`, `GND`, `CS`, and `CLK` across the chain.

`CS` must be an output and idle HIGH:

```cpp
pinMode(CS, OUTPUT);
digitalWrite(CS, HIGH);
```

---

## Quick start

```cpp
#include <Arduino.h>
#include <SPI.h>
#include <Max7219.h>

const uint8_t CS = 4;

// 1 MHz SPI, CS pin 4, one module
Max7219 max7(1000000, CS, 1);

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
  digitalWrite(CS, HIGH);

  SPI.begin(); // XIAO ESP32S3: SPI.begin(7, 8, 9, 4);

  max7.init(false, false, DecodeMode::None, 7, 8);
  max7.write_all_digits(0, 0, heart);
}

void loop()
{
}
```

`init()` configures the chip and clears the digit RAM. `write_all_digits(start, end, rows)` writes the same 8-row bitmap to the selected module range.

---

## Module numbering

- `0` = nearest / first module (DIN side)
- `modules - 1` = farthest / last module (DOUT side)
- `start` and `end` are inclusive

Examples:

```cpp
max7.write_all_digits(0, 0, bitmap);   // module 0 only
max7.write_all_digits(0, 3, bitmap);   // all four modules
max7.write_all_digits(1, 2, bitmap);   // modules 1 and 2
```

For a single module, always use `0, 0`.

---

## API

### Constructor

```cpp
Max7219(uint32_t hz, uint8_t cs, uint8_t modules);
```

- `hz` — initial SPI clock in Hz (for example `1000000` for 1 MHz)
- `cs` — chip-select pin
- `modules` — number of MAX7219 chips in the chain

The effective SPI clock is clamped to **10 MHz**, the MAX7219’s datasheet maximum. Values passed above 10 MHz are capped during the transfer.

### SPI clock speed

```cpp
void set_clock_speed(uint32_t hz);
```

Changes the SPI clock for subsequent transfers.

```cpp
max7.set_clock_speed(4000000); // 4 MHz
```

- SPI the effective clock is clamped to **10 MHz** as mentioned by the datasheet.
- This is done in the Arduino adapter.
- `1000000` (1 MHz) is a safe default.
- `1–4 MHz` is usually reliable on breadboards and with jumper wires.
- Up to `10 MHz` is possible with short wires and a clean layout.
- Changing the SPI clock does **not** change LED brightness or the display refresh rate. Those are controlled by the intensity register and the chip’s internal scan oscillator; only the speed of register/frame writes changes.

Call it while the SPI bus is idle. The new speed applies from the next transfer.

### Initialization

```cpp
void init(bool shutdown = false,
          bool display_test = false,
          DecodeMode mode = DecodeMode::None,
          uint8_t scan_limit = 7,
          uint8_t intensity = 6);
```

- `shutdown` — leave the display in shutdown mode after init
- `display_test` — leave display-test mode on after init
- `mode` — `DecodeMode` value
- `scan_limit` — `0`–`7`; `7` means scan all 8 rows/digits
- `intensity` — `0`–`15`; `0` is minimum brightness, not off

`init()` also clears the digit registers.

### Register writes

```cpp
void write(uint8_t start, uint8_t end,
           uint8_t register_addr, uint8_t data);
```

Writes one register to every module in `start..end`.

```cpp
void write_all_digits(uint8_t start, uint8_t end,
                      const uint8_t rows[8]);
```

Writes eight digit registers (`0x01`–`0x08`) from an 8-byte array.

```cpp
void clear_all_digits(uint8_t start, uint8_t end);
```

Clears all eight digit registers in the selected module range.

```cpp
void clear_register(uint8_t start, uint8_t end,
                    uint8_t register_addr);
```

Writes `0x00` to one register. Be careful with `SHUTDOWN_REGISTER` and `DISPLAY_TEST_REGISTER` — clearing those does not necessarily mean “normal operation.”

### Control registers

```cpp
bool set_intensity(uint8_t start, uint8_t end, uint8_t level_0_to_15);
```

`level_0_to_15` is `0`–`15`. Returns `false` if out of range.

```cpp
bool set_scan_limit(uint8_t start, uint8_t end, uint8_t digit_0_to_7);
```

`digit_0_to_7` is `0`–`7`. Returns `false` if out of range.

```cpp
void shutdown(uint8_t start, uint8_t end, bool shutdown = true);
```

`true` blanks the selected modules; `false` returns them to normal operation.

```cpp
void display_test(uint8_t start, uint8_t end, bool test = true);
```

`true` turns all LEDs on; `false` returns to normal display.

```cpp
void set_decode_mode(uint8_t start, uint8_t end, DecodeMode mode);
```

### DecodeMode

| Value | Meaning |
|---|---|
| `DecodeMode::None` | `0x00` — no decode, raw segments / matrix |
| `DecodeMode::Digit0` | `0x01` — Code B for digit 0 only |
| `DecodeMode::Digits0to3` | `0x0F` — Code B for digits 0–3 |
| `DecodeMode::All` | `0xFF` — Code B for all digits |

Use `DecodeMode::None` for an 8x8 LED matrix. Use `DecodeMode::All` for a 7-segment display.

### Other methods

The driver also exposes register-address helpers:

```cpp
max7.NO_OP_REGISTER();
max7.DIGIT_0_REGISTER();
max7.DIGIT_1_REGISTER();
// ...
max7.DIGIT_7_REGISTER();
max7.DECODE_MODE_REGISTER();
max7.INTENSITY_REGISTER();
max7.SCAN_LIMIT_REGISTER();
max7.SHUTDOWN_REGISTER();
max7.DISPLAY_TEST_REGISTER();
```

---

## 7-segment example

```cpp
Max7219 max7(1000000, CS, 1);

void setup()
{
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  SPI.begin();

  max7.init(false, false, DecodeMode::All, 7, 8);

  max7.write(0, 0, 0x01, 0x01); // digit 0 -> 1
  max7.write(0, 0, 0x02, 0x02); // digit 1 -> 2
  max7.write(0, 0, 0x03, 0x03); // digit 2 -> 3
  max7.write(0, 0, 0x04, 0x04); // digit 3 -> 4
  max7.write(0, 0, 0x05, 0x85); // digit 4 -> 5. (decimal point)
}
```

---

## Examples

- [`examples/Draw_Bitmap`](examples/Draw_Bitmap/) — draw a heart on a single 8x8 module
- [`examples/Four_Module_Chain`](examples/Four_Module_Chain/) — different images and brightness on four chained modules
- [`examples/Control_Registers`](examples/Control_Registers/) — intensity, scan limit, display test, decode mode, shutdown, and clock speed

Each example is a complete Arduino sketch.

---

## Notes

- **Call `SPI.begin()` yourself** before using the driver.
- **Set `CS` as an output and HIGH** before the first write.
- The MAX7219 keeps its digit RAM as long as it has power. `init()` clears it; power-cycling also clears it.
- **Display-test mode is sticky.** If the display is stuck all-on, call `display_test(0, 0, false)` and/or power-cycle the MAX7219.
- **Do not power a 4-in-1 chain from the ESP32's 5V pin at high brightness.** Use a separate 5V supply and connect the grounds together.
- The driver sends raw row bytes. If your module is mounted vertically or rotated, rotate your bitmap before calling `write_all_digits()`.
- The driver assumes one shared `CS` line for the whole chain.
- `set_clock_speed()` changes only the SPI transfer speed; it does not change LED brightness or the display refresh rate. The effective clock is clamped to 10 MHz.
- The driver is not thread-safe; guard the SPI bus if you share it with other devices.

---

## Troubleshooting

**Nothing lights up**

- Did you call `SPI.begin()`?
- Is `CS` an output and HIGH before the first write?
- Did you call `init()`?
- Is the MAX7219 powered from 5V with a common ground?
- Is the module connected to its **input** header (`DIN`), not the output header (`DOUT`)?
- For a 4-module chain, is `modules` set to `4`?

**Display stays all-on**

- The chip is in display-test mode. Send `display_test(0, 0, false)` and power-cycle the MAX7219.
- Check that the `CS` high pulses are long enough; add a short delay after raising `CS` if needed.

**Only the last module updates**

- You are sending one word to a chain. Use the correct `modules` count and write range.

**Wrong rows/columns**

- The PCB wiring decides the orientation. Rotate/mirror the bitmap in your application layer.

**Old pixels remain**

- The MAX7219 does not clear its RAM on reset. Call `clear_all_digits()` or `init()`.

---

## License

MIT License.
