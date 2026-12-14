#pragma once
#include <stdint.h>
#include <stddef.h>

enum spi_mode
{
    MODE_0,
    MODE_1,
    MODE_2,
    MODE_3
};
enum spi_bit_order
{
    LSB_FIRST,
    MSB_FIRST
};

struct spi_config
{
    uint32_t max_hz;
    uint32_t hz;
    uint8_t mosi_idle_byte;
    spi_mode mode;
    spi_bit_order order;
};

struct spi_bus
{
    void *ctx;
    void (*select)(void *ctx, bool active);
    void (*transfer)(void *ctx, const uint8_t *out, uint8_t *in, size_t n);
    void (*set_speed)(void *ctx, uint32_t hz);
};
