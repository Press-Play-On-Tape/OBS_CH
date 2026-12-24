#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed three pieces from the SD card (original/music:
//  OBS_00.raw, the title theme; OBS_01.raw, the boss; OBS_02.raw, a boss
//  blowing up) and played five sampled effects (original/src/sounds). CHGame
//  plays one note at a time, so each effect is a step table shaped like the
//  sample it replaces (its pitch and length, measured from the sample), and
//  the themes are melodies written for the buzzer on the originals' chords
//  and speeds.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // Laser: a zap dropping from high to low, very fast.
    AUDIO_STEPS(LASER) = { AUDIO_STEP(4600, 1400, 45), AUDIO_STEP(1400, 330, 50), AUDIO_STEP(330, 120, 45) };

    // Mini_Explosion: a short rough thump.
    AUDIO_STEPS(MINI_EXPLOSION) = { AUDIO_STEP(420, 300, 30), AUDIO_STEP(220, 140, 30), AUDIO_STEP(340, 200, 30),
                                    AUDIO_STEP(180, 120, 40), AUDIO_STEP(260, 100, 70) };

    // Player_Hit: a falling groan, then a crackle.
    AUDIO_STEPS(PLAYER_HIT) = { AUDIO_STEP(520, 130, 160), AUDIO_STEP(1600, 1100, 24), AUDIO_STEP(130, 80, 110) };

    // Typewriter, the story being typed: a click.
    AUDIO_STEPS(TYPEWRITER) = { AUDIO_STEP(3400, 2600, 10) };

    // Health: two climbing sweeps, then fainter ones.
    AUDIO_STEPS(HEALTH) = { AUDIO_STEP(400, 960, 90), AUDIO_STEP(540, 1800, 150), AUDIO_REST(20),
                            AUDIO_STEP(600, 1800, 130), AUDIO_REST(30), AUDIO_STEP(760, 1580, 100) };

    // OBS_02, a boss blowing up: a long broken rumble.
    AUDIO_STEPS(BOSS_EXPLOSION) = { AUDIO_STEP(180, 300, 60), AUDIO_STEP(600, 280, 70), AUDIO_STEP(300, 200, 90), AUDIO_STEP(480, 150, 100),
                                    AUDIO_STEP(160, 130, 120), AUDIO_STEP(420, 260, 90), AUDIO_STEP(440, 340, 100), AUDIO_STEP(380, 170, 120),
                                    AUDIO_STEP(210, 100, 140), AUDIO_STEP(400, 280, 90), AUDIO_STEP(200, 90, 220) };

    // In the order of SoundEffect (src/utils/Enums.h).
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(LASER, 1),
        AUDIO_EFFECT(MINI_EXPLOSION, 2),
        AUDIO_EFFECT(PLAYER_HIT, 2),
        AUDIO_EFFECT(TYPEWRITER, 0),
        AUDIO_EFFECT(HEALTH, 3),
        AUDIO_EFFECT(BOSS_EXPLOSION, 5),
    };


    // The title theme: (MIDI note, length) pairs, 0 = a rest. C minor, over
    // the original's bass (C, B flat, G, F), an eighth note a unit.
    static const uint8_t THEME_NOTES[] = {
        84,1, 84,1, 0,1, 82,1, 84,2, 79,1, 79,1,    77,1, 77,1, 0,1, 78,1, 79,2, 0,2,
        84,1, 84,1, 0,1, 82,1, 84,2, 87,1, 87,1,    86,1, 84,1, 82,1, 79,1, 84,2, 0,2,
        91,2, 89,1, 87,1, 89,2, 84,2,               87,2, 86,1, 84,1, 82,2, 79,2,
        80,1, 80,1, 84,1, 87,1, 86,2, 83,2,         84,1, 79,1, 77,1, 79,1, 84,2, 0,2,
    };

    static const audio::Melody THEME = { THEME_NOTES, sizeof(THEME_NOTES) / 2, 236, 24 };

    // The boss: the original's nagging B, C, E, F sharp figure over E minor,
    // C, G and B, its bass note coming back under it.
    static const uint8_t BOSS_NOTES[] = {
        76,1, 84,1, 88,1, 84,1, 83,1, 84,1, 76,1, 90,1, 83,1, 90,1, 84,1, 83,1, 76,1, 84,1, 88,1, 84,1,     // E minor
        72,1, 84,1, 88,1, 84,1, 83,1, 84,1, 72,1, 90,1, 83,1, 90,1, 84,1, 83,1, 72,1, 84,1, 88,1, 84,1,     // C
        79,1, 84,1, 88,1, 84,1, 83,1, 84,1, 79,1, 90,1, 83,1, 90,1, 84,1, 83,1, 79,1, 84,1, 88,1, 84,1,     // G
        71,1, 84,1, 88,1, 84,1, 83,1, 84,1, 71,1, 90,1, 83,1, 90,1, 84,1, 83,1, 71,1, 87,1, 90,1, 87,1,     // B
    };

    static const audio::Melody BOSS = { BOSS_NOTES, sizeof(BOSS_NOTES) / 2, 182, 30 };

}
