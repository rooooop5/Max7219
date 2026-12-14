#pragma once
#include "spi_bus.h"

enum class DecodeMode : uint8_t
{
  None = 0x00,
  Digit0 = 0x01,
  Digits0to3 = 0x0F,
  All = 0xFF
};

class cppmax7219
{
private:
  static constexpr uint8_t _NO_OP_REGISTER = 0x00;
  static constexpr uint8_t _DIGIT_0_REGISTER = 0x01;
  static constexpr uint8_t _DIGIT_1_REGISTER = 0x02;
  static constexpr uint8_t _DIGIT_2_REGISTER = 0x03;
  static constexpr uint8_t _DIGIT_3_REGISTER = 0x04;
  static constexpr uint8_t _DIGIT_4_REGISTER = 0x05;
  static constexpr uint8_t _DIGIT_5_REGISTER = 0x06;
  static constexpr uint8_t _DIGIT_6_REGISTER = 0x07;
  static constexpr uint8_t _DIGIT_7_REGISTER = 0x08;
  static constexpr uint8_t _DECODE_MODE_REGISTER = 0x09;
  static constexpr uint8_t _INTENSITY_REGISTER = 0x0A;
  static constexpr uint8_t _SCAN_LIMIT_REGISTER = 0x0B;
  static constexpr uint8_t _SHUTDOWN_REGISTER = 0x0C;
  static constexpr uint8_t _DISPLAY_TEST_REGISTER = 0x0F;

  spi_bus _spi;
  uint8_t _modules;
  int16_t _destination_module;

  void _write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data);

public:
  cppmax7219(uint8_t modules);
  cppmax7219(spi_bus &spi, uint8_t modules);
  void set_spi_bus(spi_bus &spi);
  uint8_t NO_OP_REGISTER()
  {
    return this->_NO_OP_REGISTER;
  }
  uint8_t DIGIT_0_REGISTER()
  {
    return this->_DIGIT_0_REGISTER;
  }
  uint8_t DIGIT_1_REGISTER()
  {
    return this->_DIGIT_1_REGISTER;
  }
  uint8_t DIGIT_2_REGISTER()
  {
    return this->_DIGIT_2_REGISTER;
  }
  uint8_t DIGIT_3_REGISTER()
  {
    return this->_DIGIT_3_REGISTER;
  }
  uint8_t DIGIT_4_REGISTER()
  {
    return this->_DIGIT_4_REGISTER;
  }
  uint8_t DIGIT_5_REGISTER()
  {
    return this->_DIGIT_5_REGISTER;
  }
  uint8_t DIGIT_6_REGISTER()
  {
    return this->_DIGIT_6_REGISTER;
  }
  uint8_t DIGIT_7_REGISTER()
  {
    return this->_DIGIT_7_REGISTER;
  }
  uint8_t DECODE_MODE_REGISTER()
  {
    return this->_DECODE_MODE_REGISTER;
  }
  uint8_t INTENSITY_REGISTER()
  {
    return this->_INTENSITY_REGISTER;
  }
  uint8_t SCAN_LIMIT_REGISTER()
  {
    return this->_SCAN_LIMIT_REGISTER;
  }
  uint8_t SHUTDOWN_REGISTER()
  {
    return this->_SHUTDOWN_REGISTER;
  }
  uint8_t DISPLAY_TEST_REGISTER()
  {
    return this->_DISPLAY_TEST_REGISTER;
  }
  void set_clock_speed(uint32_t speed);
  void write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data);
  void write_all_digits(uint8_t start, uint8_t end, const uint8_t rows[8]);
  void clear_all_digits(uint8_t start, uint8_t end);
  void clear_register(uint8_t start, uint8_t end, uint8_t register_addr);
  bool set_intensity(uint8_t start, uint8_t end, uint8_t level_0_to_15);
  bool set_scan_limit(uint8_t start, uint8_t end, uint8_t digit_0_to7);
  void shutdown(uint8_t start, uint8_t end, bool shutdown = true);
  void display_test(uint8_t start, uint8_t end, bool display_test = true);
  void set_decode_mode(uint8_t start, uint8_t end, DecodeMode mode);
  bool init(bool shutdown = false, bool display_test = false, DecodeMode mode = DecodeMode::None, uint8_t scan_limit = 7, uint8_t intensity = 6);
};
