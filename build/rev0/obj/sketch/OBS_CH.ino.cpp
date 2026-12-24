#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/OBS_CH/OBS_CH.ino"
// O.B.S. (One Button Shooter), for CHGame.
//
// Space debris has broken your steering, but firing the laser turns the ship
// round: one button to shoot and to steer. Avoid the asteroids, shoot the
// enemies and the bosses, and fly home. The original is Press Play On Tape's
// Pokitto game (its files are kept in original/).
//
// The Pokitto drew the game on 110 x 88. Here the pictures are the same size
// and the play area is CHGame's whole 128 x 128: see src/utils/Constants.h.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/OBS.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("OBS 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(Constants::FrameRate_Menus);

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    gfx_flushAsync();

}
