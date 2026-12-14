#include "Max7219.h"

Max7219::Max7219(uint32_t hz, uint8_t cs, uint8_t modules) : _spi_ctx{.cs = cs, .spi = SPI, .config = spi_config{}},
                                                             _display(modules)
{
    spi_config config{.max_hz = 10000000, .hz = hz, .mosi_idle_byte = 0x00, .mode = spi_mode::MODE_0, .order = spi_bit_order::MSB_FIRST};
    _spi_ctx.config = config;
    spi_bus port{.ctx = &_spi_ctx, .select = &arduino_select, .transfer = &arduino_transfer, .set_speed = &arduino_set_speed};
    _display.set_spi_bus(port);
}

void Max7219::set_clock_speed(uint32_t hz)
{
    this->_display.set_clock_speed(hz);
}
void Max7219::write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data)
{
    this->_display.write(start, end, register_addr, data);
}
void Max7219::write_all_digits(uint8_t start, uint8_t end, const uint8_t rows[8])
{
    this->_display.write_all_digits(start, end, rows);
}
void Max7219::clear_all_digits(uint8_t start, uint8_t end)
{
    this->_display.clear_all_digits(start, end);
}
void Max7219::clear_register(uint8_t start, uint8_t end, uint8_t register_addr)
{
    this->_display.clear_register(start, end, register_addr);
}
bool Max7219::set_intensity(uint8_t start, uint8_t end, uint8_t level_0_to_15)
{
    return this->_display.set_intensity(start, end, level_0_to_15);
}
bool Max7219::set_scan_limit(uint8_t start, uint8_t end, uint8_t digit_0_to_7)
{
    return this->_display.set_scan_limit(start, end, digit_0_to_7);
}
void Max7219::shutdown(uint8_t start, uint8_t end, bool shutdown)
{
    this->_display.shutdown(start, end, shutdown);
}
void Max7219::display_test(uint8_t start, uint8_t end, bool display_test)
{
    this->_display.display_test(start, end, display_test);
}
void Max7219::set_decode_mode(uint8_t start, uint8_t end, DecodeMode mode)
{
    this->_display.set_decode_mode(start, end, mode);
}
void Max7219::init(bool shutdown, bool display_test, DecodeMode mode, uint8_t scan_limit, uint8_t intensity)
{
    this->_display.init(shutdown, display_test, mode, scan_limit, intensity);
}