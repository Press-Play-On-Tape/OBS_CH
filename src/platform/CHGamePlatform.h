#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library O.B.S. used, rebuilt on CHGame's.
//
//  The Pokitto ran the game in its 110 x 88 mode, so its pictures are
//  already at CHGame's scale: everything here draws in the screen's own
//  pixels, 1:1. The play area is CHGame's whole 128 x 128 (Constants.h).
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFFFF = came up this poll).
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool held(uint8_t b) const                      { return states[b] != 0 && states[b] != 0xFFFF; }

            bool pressedABC() const                         { return pressed(BTN_A) || pressed(BTN_B) || pressed(BTN_C); }
            bool pressedFire() const {                      // the one button: any of them but START
                return pressed(BTN_A) || pressed(BTN_B) || pressed(BTN_LEFT) || pressed(BTN_RIGHT) || pressed(BTN_UP) || pressed(BTN_DOWN);
            }

        private:

            uint16_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

        static void setFrameRate(uint8_t fps)               { chgame.setFrameRate(fps); }

    };

    class Display {

        public:

            static void clear(uint8_t c = 0)                { gfx_clear(c); }

            // A sprite (src/images/Sprites.h) at a place on the screen.
            static void drawBitmap(int16_t x, int16_t y, const uint8_t *image) { sprite4(image, x, y); }

            static void drawPixel(int16_t x, int16_t y, uint8_t c) { gfx_pixel(x, y, c); }
            static void drawFastHLine(int16_t x, int16_t y, int16_t w, uint8_t c) { gfx_hline(x, y, w, c); }
            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) { gfx_fillRect(x, y, w, h, c); }
            static void drawCircle(int16_t x, int16_t y, int16_t r, uint8_t c) { gfx_circle(x, y, r, c); }
            static void fillCircle(int16_t x, int16_t y, int16_t r, uint8_t c) { gfx_fillCircle(x, y, r, c); }

            // The Pokitto's fontTiny (art/Font.png). Returns the x after it.
            static int16_t print(int16_t x, int16_t y, char ch, uint8_t c);
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c);

    };

}

// The game's random numbers, as the Pokitto's random() gave them (an
// xorshift here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
