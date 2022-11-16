#ifndef pixel_h
#define pixel_h

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint16_t pixel_t;

pixel_t pixel3_crear(bool r, bool g, bool b);
void pixel3_a_rgb(pixel_t pixel3, uint8_t *r, uint8_t *g, uint8_t *b);
pixel_t pixel12_crear(uint8_t r, uint8_t g, uint8_t b);
void pixel12_a_rgb(pixel_t pixel12, uint8_t *r, uint8_t *g, uint8_t *b);

#endif