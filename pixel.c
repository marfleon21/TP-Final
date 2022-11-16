#include "pixel.h"
#include <stdbool.h>


pixel_t pixel3_crear(bool r, bool g, bool b)
{
    return (((r << 1) | g) << 1) | b;
}

void pixel3_a_rgb(pixel_t pixel3, uint8_t *r, uint8_t *g, uint8_t *b)
{
    *b = pixel3 & 0x1;
    *g = pixel3 & 0x2;
    *r = pixel3 & 0x4;
    if (*b)
        *b = 255;
    if (*g)
        *g = 255;
    if (*r)
        *r = 255;
    return;
}

pixel_t pixel12_crear(uint8_t r, uint8_t g, uint8_t b)
{
    return (((r << 4) | g) << 4) | b;
}

void pixel12_a_rgb(pixel_t pixel12, uint8_t *r, uint8_t *g, uint8_t *b)
{
    *b = ((pixel12 & 0xf)) << 4;
    *g = (pixel12 & 0xf0);
    *r = (pixel12 & 0xf00) >> 4;
    return;
}