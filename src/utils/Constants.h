#pragma once

#include <stdint.h>

// ---------------------------------------

namespace Constants {

    // The play area is CHGame's whole screen (the Pokitto's was 110 x 88). It
    // is about 1.7 times the size, so there is more of everything in it, and
    // it is as crowded as the original's was.

    constexpr uint8_t Screen_Width = 128;
    constexpr uint8_t Screen_Height = 128;

    constexpr uint8_t Player_Bottom = Screen_Height - 10;       // as far down as the ship goes
    constexpr uint8_t Spawn_Range = 112;                        // asteroids and enemies start up to this far off the right
    constexpr uint8_t Spawn_Tries = 60;                         // looking for a free place, before taking any
    constexpr uint8_t Enemy_Range = Screen_Height - 64;         // how far down a Path::Large enemy may be moved
    constexpr uint8_t Boss_X = Screen_Width - 28;               // where a boss stops
    constexpr uint8_t Boss_Top = 30;                            // the top of its path, on top of Enemy_Path_Medium

    constexpr uint8_t FrameRate_Menus = 60;
    constexpr uint8_t FrameRate_Start = 50;                     // the game gets faster with the score ..
    constexpr uint8_t FrameRate_Max = 80;                       // .. up to this

    constexpr uint8_t StarField_Size = 42;
    constexpr uint8_t SmallAsteroid_Size = 7;
    constexpr int8_t SmallAsteroid_OffScreen = -9;
    constexpr uint8_t LargeAsteroid_Size = 6;
    constexpr int8_t LargeAsteroid_OffScreen = -19;
    constexpr uint8_t Enemy_Size = 6;
    constexpr int8_t Enemy_OffScreen = -12;
    constexpr uint8_t Health_Factor = 8;
    constexpr uint8_t ScoreDistance = 96;
    constexpr uint8_t Bullet_Count = 2;
    constexpr uint8_t Boss_Bullet_Count = 6;
    constexpr uint8_t Boss_Bullet_Random = 24;
    constexpr uint8_t Bullet_None = 255;
    constexpr uint8_t Particle_Count = 75;
    constexpr uint8_t Particle_None = 255;
    constexpr uint8_t Shockwave_Count = 20;
    constexpr uint8_t Shockwave_None = 255;

    constexpr uint8_t Enemy_Path_Large[] = { 26, 24, 22, 20, 18, 16, 14, 12, 10, 9, 8, 7, 6, 5, 4, 4, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 2, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 42, 44, 45, 46, 47, 48, 49, 50, 50, 51, 51, 52, 52, 52, 52, 52, 52, 51, 51, 50, 50, 49, 49, 48, 47, 45, 44, 42, 41, 40, 38, 37, 35, 34, 32, 30, 28, };
    constexpr uint8_t Enemy_Path_Medium[] = { 15, 14, 13, 11, 10, 8, 7, 6, 5, 4, 3, 3, 2, 2, 2, 1, 1, 1, 1, 1, 2, 2, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 25, 26, 26, 26, 27, 27, 27, 27, 27, 26, 26, 26, 25, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, };
    constexpr uint8_t Enemy_Path_Small[] = { 18, 7, 6, 5, 4, 3, 3, 2, 2, 1, 1, 1, 1, 2, 2, 3, 3, 4, 5, 6, 7, 8, 9, 9, 10, 10, 11, 11, 11, 11, 10, 10, 9, 9, 8, 7, };

};


