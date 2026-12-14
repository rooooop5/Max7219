#pragma once
#include "cppsrc/spi_bus.h"
#include "cppsrc/cppmax7219.h"
#include "cppsrc/arduino/arduino_port.h"

class Max7219
{
    arduino_spi_ctx _spi_ctx;
    cppmax7219 _display;

public:
    Max7219(uint32_t hz, uint8_t cs, uint8_t modules);
    uint8_t NO_OP_REGISTER()
    {
        return this->_display.NO_OP_REGISTER();
    }
    uint8_t DIGIT_0_REGISTER()
    {
        return this->_display.DIGIT_0_REGISTER();
    }
    uint8_t DIGIT_1_REGISTER()
    {
        return this->_display.DIGIT_1_REGISTER();
    }
    uint8_t DIGIT_2_REGISTER()
    {
        return this->_display.DIGIT_2_REGISTER();
    }
    uint8_t DIGIT_3_REGISTER()
    {
        return this->_display.DIGIT_3_REGISTER();
    }
    uint8_t DIGIT_4_REGISTER()
    {
        return this->_display.DIGIT_4_REGISTER();
    }
    uint8_t DIGIT_5_REGISTER()
    {
        return this->_display.DIGIT_5_REGISTER();
    }
    uint8_t DIGIT_6_REGISTER()
    {
        return this->_display.DIGIT_6_REGISTER();
    }
    uint8_t DIGIT_7_REGISTER()
    {
        return this->_display.DIGIT_7_REGISTER();
    }
    uint8_t DECODE_MODE_REGISTER()
    {
        return this->_display.DECODE_MODE_REGISTER();
    }
    uint8_t INTENSITY_REGISTER()
    {
        return this->_display.INTENSITY_REGISTER();
    }
    uint8_t SCAN_LIMIT_REGISTER()
    {
        return this->_display.SCAN_LIMIT_REGISTER();
    }
    uint8_t SHUTDOWN_REGISTER()
    {
        return this->_display.SHUTDOWN_REGISTER();
    }
    uint8_t DISPLAY_TEST_REGISTER()
    {
        return this->_display.DISPLAY_TEST_REGISTER();
    }
    // Change the SPI clock speed for subsequent transfers.
    // The Arduino adapter clamps the effective clock to 10 MHz.
    // Does not affect LED brightness or the display refresh rate.
    void set_clock_speed(uint32_t hz);
    void write(uint8_t start, uint8_t end, const uint8_t register_addr, const uint8_t data);
    void write_all_digits(uint8_t start, uint8_t end, const uint8_t rows[8]);
    void clear_all_digits(uint8_t start, uint8_t end);
    void clear_register(uint8_t start, uint8_t end, uint8_t register_addr);
    bool set_intensity(uint8_t start, uint8_t end, uint8_t level_0_to_15);
    bool set_scan_limit(uint8_t start, uint8_t end, uint8_t digit_0_to7);
    void shutdown(uint8_t start, uint8_t end, bool shutdown = true);
    void display_test(uint8_t start, uint8_t end, bool _display_test = true);
    void set_decode_mode(uint8_t start, uint8_t end, DecodeMode mode);
    void init(bool shutdown = false, bool _display_test = false, DecodeMode mode = DecodeMode::None, uint8_t scan_limit = 7, uint8_t intensity = 6);
};