#pragma once

#include <stdint.h>

typedef struct {
    int16_t year;
    int8_t day;
    void (*solve)(const char* input);
} AoCSolution;
