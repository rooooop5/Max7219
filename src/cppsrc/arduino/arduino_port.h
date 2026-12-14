#pragma once
#include <Arduino.h>
#include <SPI.h>
#include "../spi_bus.h"

struct arduino_spi_ctx
{
    uint8_t cs;
    SPIClass &spi;
    spi_config config;
};

void arduino_select(void *ctx, bool active);
void arduino_transfer(void *ctx, const uint8_t *out, uint8_t *in, size_t n);
void arduino_set_speed(void *ctx, uint32_t hz);