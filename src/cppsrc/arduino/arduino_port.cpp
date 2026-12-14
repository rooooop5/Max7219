#include <Arduino.h>
#include <SPI.h>
#include "arduino_port.h"
#include "../spi_bus.h"

void arduino_select(void *ctx, bool active)
{
    arduino_spi_ctx *arduino_ctx = static_cast<arduino_spi_ctx *>(ctx);
    digitalWrite(arduino_ctx->cs, active ? LOW : HIGH);
}

void arduino_set_speed(void *ctx, uint32_t hz)
{
    arduino_spi_ctx *arduino_ctx = static_cast<arduino_spi_ctx *>(ctx);
    arduino_ctx->config.hz = hz;
}

void arduino_transfer(void *ctx, const uint8_t *out, uint8_t *in, size_t n)
{
    arduino_spi_ctx *arduino_ctx = static_cast<arduino_spi_ctx *>(ctx);
    spi_config &config = arduino_ctx->config;
    arduino_ctx->spi.beginTransaction(SPISettings(config.hz > config.max_hz ? config.max_hz : config.hz, MSBFIRST, SPI_MODE0));
    for (size_t i = 0; i < n; i++)
    {
        if (in)
            in[i] = arduino_ctx->spi.transfer(out ? out[i] : config.mosi_idle_byte);
        else
            arduino_ctx->spi.transfer(out ? out[i] : config.mosi_idle_byte);
    }
    arduino_ctx->spi.endTransaction();
}