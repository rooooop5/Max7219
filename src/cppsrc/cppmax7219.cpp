#include "cppmax7219.h"

cppmax7219::cppmax7219(uint8_t modules) : _modules(modules)
{
}
cppmax7219::cppmax7219(spi_bus &spi, uint8_t modules) : _spi(spi), _modules(modules)
{
}

void cppmax7219::set_spi_bus(spi_bus &spi)
{
  this->_spi = spi;
}

void cppmax7219::set_clock_speed(uint32_t speed)
{
  _spi.set_speed(_spi.ctx, speed);
}

void cppmax7219::_write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data)
{
  uint8_t reg_addr_buffer[1] = {register_addr};
  uint8_t data_buffer[1] = {data};
  uint8_t no_op_reg_buffer[1] = {_NO_OP_REGISTER};
  uint8_t dont_care_buffer[1] = {0x00};

  if (end > _modules - 1)
    end = _modules - 1;

  _spi.select(_spi.ctx, true);

  for (uint8_t i = this->_modules; i > 0; i--)
  {
    uint8_t chip = i - 1;
    if (chip >= start && chip <= end)
    {
      this->_spi.transfer(_spi.ctx, reg_addr_buffer, nullptr, 1);
      this->_spi.transfer(_spi.ctx, data_buffer, nullptr, 1);
    }
    else
    {
      this->_spi.transfer(_spi.ctx, no_op_reg_buffer, nullptr, 1);
      this->_spi.transfer(_spi.ctx, dont_care_buffer, nullptr, 1);
    }
  }

  _spi.select(_spi.ctx, false);
}

void cppmax7219::write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data)
{
  this->_write(start, end, register_addr, data);
}

void cppmax7219::write_all_digits(uint8_t start, uint8_t end, const uint8_t rows[8])
{
  for (uint8_t i = 0; i < 8; i++)
  {
    this->_write(start, end, this->_DIGIT_0_REGISTER + i, rows[i]);
  }
}

void cppmax7219::clear_all_digits(uint8_t start, uint8_t end)
{
  for (uint8_t i = 0; i < 8; i++)
  {
    this->_write(start, end, this->_DIGIT_0_REGISTER + i, 0x00);
  }
}

void cppmax7219::clear_register(uint8_t start, uint8_t end, uint8_t register_addr)
{
  this->_write(start, end, register_addr, 0x00);
}

bool cppmax7219::set_intensity(uint8_t start, uint8_t end, uint8_t level_0_to_15)
{
  if (level_0_to_15 > 15)
    return false;

  this->_write(start, end, this->_INTENSITY_REGISTER, level_0_to_15);
  return true;
}

bool cppmax7219::set_scan_limit(uint8_t start, uint8_t end, uint8_t digit_0_to_7)
{
  if (digit_0_to_7 > 7)
    return false;

  this->_write(start, end, this->_SCAN_LIMIT_REGISTER, digit_0_to_7);
  return true;
}

void cppmax7219::shutdown(uint8_t start, uint8_t end, bool shutdown)
{
  if (shutdown)
  {
    this->_write(start, end, this->_SHUTDOWN_REGISTER, 0x00);
    return;
  }
  this->_write(start, end, this->_SHUTDOWN_REGISTER, 0x01);
}

void cppmax7219::display_test(uint8_t start, uint8_t end, bool display_test)
{
  if (display_test)
  {
    this->_write(start, end, this->_DISPLAY_TEST_REGISTER, 0x01);
    return;
  }
  this->_write(start, end, this->_DISPLAY_TEST_REGISTER, 0x00);
}

void cppmax7219::set_decode_mode(uint8_t start, uint8_t end, DecodeMode mode)
{
  this->_write(start, end, this->_DECODE_MODE_REGISTER, static_cast<uint8_t>(mode));
}

bool cppmax7219::init(bool shutdown, bool display_test, DecodeMode mode, uint8_t scan_limit, uint8_t intensity)
{
  if (_modules < 1)
    return false;
  this->shutdown(0, this->_modules, shutdown);
  this->display_test(0, this->_modules, display_test);
  if (!(this->set_scan_limit(0, this->_modules, scan_limit)))
    this->set_scan_limit(0, this->_modules, 7);
  if (!(this->set_intensity(0, this->_modules, intensity)))
    this->set_intensity(0, this->_modules, 6);
  this->set_decode_mode(0, this->_modules, mode);
  this->clear_all_digits(0, this->_modules);
  return true;
}
