#pragma once

// The art: every sprite is a PNG in art/, built into Sprites.h / Sprites.cpp
// by scripts/make_art.py. The sets the game picks from by number are here
// (Images.cpp), in the original's order.

#include "Sprites.h"

namespace Images {

    extern const uint8_t * const BigAsteroid[];             // by type
    extern const uint8_t * const ShipParticle[];            // the ship's flame, 2 frames
    extern const uint8_t * const GetHealth[];
    extern const uint8_t * const Hit[];                     // 0-2 the player's bullet, 3-5 a boss's
    extern const uint8_t * const Hit360[];                  // two bullets meeting
    extern const uint8_t * const Muzzle[];
    extern const uint8_t * const Bosses_Green[];
    extern const uint8_t * const Bosses_Blue[];
    extern const uint8_t * const Numbers[];                 // the HUD's figures
    extern const uint8_t * const Sounds[];                  // by SoundEffects: Both, Music, SFX, None

}
