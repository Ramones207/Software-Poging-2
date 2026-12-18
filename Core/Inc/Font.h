#ifndef FONT_H
#define FONT_H

#include <stdint.h>

typedef struct {
    const char            *name;
    int                    height;      // FONT_HEIGHT van dit font
    int                    first_char;  // meestal 32
    int                    last_char;   // meestal 126
    const uint32_t         *data;   // [aantal_tekens][max_hoogte]
    const uint8_t         *width;       // breedte per teken
} Font;

#endif