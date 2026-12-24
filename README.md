# O.B.S. (One Button Shooter) for CHGame

Space debris has broken your ship's steering, but firing the laser turns it round. One button shoots and steers. Avoid the asteroids, shoot the enemies and the bosses, and fly home.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto project is kept unchanged in [original/](original/).

## Controls

| Button | Title and story | Playing | High scores |
|---|---|---|---|
| A / B | Carry on | Fire and turn | Back to the title |
| D-pad | UP / DOWN: music, effects, both or none | Fire and turn | Back to the title |
| START | Carry on | | Hold for 1 s to clear the scores |

Holding START for 3 s goes back to the CHGame menu.

## Screen layout

The Pokitto ran the game at 110 × 88, so its pictures are already at CHGame's scale and are drawn pixel for pixel. The play area is now the whole 128 × 128 screen.

That is about 1.7 times the area, so there is more in it: 6 large asteroids and 6 enemies (the original had 4 of each), 7 small asteroids (5) and 42 stars (25). Bosses fly in the middle of the screen. A test autopilot scores about the same on this field as with the original's numbers.

The numbers are in [src/utils/Constants.h](src/utils/Constants.h). The places on the title and the high scores are at the top of [src/OBS_Title.cpp](src/OBS_Title.cpp) and [src/OBS_Game.cpp](src/OBS_Game.cpp).

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every sprite, 4×) so you can check the result.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too. Black is black.
- **Colours:** the PNGs are indexed in the game's 15 colours: the Pokitto's `palettePico`, with its colours 14 and 15 swapped (15 is clear here). Any other colour becomes the nearest of those.
- **Palette files:** `art/palette/OBS.clr` is for the Mac colour picker (Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`). `OBS.ase` is for Photoshop, Aseprite, Affinity and Pixelmator. `OBS_Splash.*` hold the splash colours. If you change `PAL` in `scripts/make_art.py`, change `src/utils/Palettes.h` to match and run `python3 scripts/make_swatches.py`.
- **Animation frames** are named `Name_00.png`, `Name_01.png` and so on. The sets are listed in [src/images/Images.cpp](src/images/Images.cpp).
- **Lettering:** `Font.png` is the font of the story and the high scores (the Pokitto's `fontTiny`), one character to each 6 × 8 cell, from the space to z. A character can be 5 wide. The HUD's figures are `Number_0` to `9`.
- **Splash screen:** the `Splash_*` images and the animation are Regicide's. They have their own palette, `SPLASH_PAL`.

`scripts/convert_pokitto_art.py` made the first PNGs. It never overwrites a PNG already in `art/` unless you name it or pass `--force`. The Pokitto project's `PowerUp` and `Boss_Hammer` pictures were never used by the game, so they are not converted.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto streamed its music from the SD card and played sampled effects, so here the title and boss themes are new melodies on the originals' chords and speeds, and each effect is a short sweep shaped like its sample. They are all in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Changes from the Pokitto version

- **Speed:** the game gets faster with the score, as before, but stops at 80 frames a second (`FrameRate_Max`). The original had no limit. The title and high scores go back to 60.
- **Bullets** disappear when they hit an enemy or a boss's hand. They used to be drawn flying on.
- **Enemies** you shoot come back once. They were put back at the edge twice, so one could jump as it came into view.
- **Bosses** flash red when a hand is hit (the original's countdown for this never ran), do not jump as they reach their place, and no longer stop bullets once destroyed.
- **After dying to a boss,** the next game no longer has that boss in it, unseen and stopping your bullets.
- **The boss warning** stays up while the boss flies in.
- **The title's** large asteroids keep coming.
- **Collecting a shield** no longer blanks the screen for a frame.
- **Skipping the story** can no longer read past its last page.

Kept as it was: a shield package always fills the shield completely, though the original's code picks a random amount first (`Player::incHealth`).

## Building

Open `OBS_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
python3 scripts/make_chgame.py # packs both into build/OBS_CH.chgame for the SD card menu
```

A build uses about 31 KB of the 50.9 KB of flash (the art is 10 KB of it), and 13.8 KB of the 18.4 KB of RAM.

The menu picture is [docs/cart.png](docs/cart.png), the title screen; `python3 scripts/make_cart.py` remakes it from the test's frames. The Pokitto original had no LICENSE file. If you add one at the top of the sketch, `make_chgame.py` includes it.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library: every screen, the sound settings, a long game, both bosses, the high scores, and many short games. It takes a few seconds, saves a frame of each screen to `scripts/host_test/shots/`, and stops on any undefined behaviour.
