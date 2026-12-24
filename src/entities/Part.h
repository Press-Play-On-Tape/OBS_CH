#pragma once

#include <stdint.h>

// One spark of an explosion. The original kept these as floats; CHGame's chip
// has no floating point, so they are 1/64ths of a pixel.

struct Part {

    static constexpr int16_t One = 64;

    int16_t x = 0;
    int16_t y = 0;
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    int16_t size = 0;

    uint8_t age = 0;
    uint8_t maxAge = 0;

    bool active = false;
    ExplosionColor color = ExplosionColor::Blue;

};
