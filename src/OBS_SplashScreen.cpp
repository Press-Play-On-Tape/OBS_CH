#include "OBS.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::splashScreen_Init() {

    this->gameState = GameState::Splash;
    this->splashScreenVariables.buttonCounter = 32;

}


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's pictures and animation, in the
//  screen's pixels and its own palette (Palettes::Splash, loaded in setup()).
//  The game's palette comes in when it is left.
//
void Game::splashScreen() {

    // Decrease button counter that prevents you skipping straight over PPOT splash ..

    if (this->splashScreenVariables.buttonCounter > 0) this->splashScreenVariables.buttonCounter--;

    if (this->splashScreenVariables.buttonCounter == 0 && PC::buttons.pressedABC()) {

        rndSeed(micros() ^ PC::frameCount);
        pal::init(Palettes::Game);
        pal::setCycling(false);
        this->gameState = GameState::Title_Init;
        PD::clear(0);                       // not the splash in the game's colours for a frame
        return;

    }


    //  Render the state ..

    constexpr int16_t CentreY = 32;

    PD::clear(0);
    PD::drawBitmap(32, CentreY + 17, Images::Splash_PPOT);

    uint8_t y = 17;

    switch ((PC::frameCount / 2) % 48) {    // Regicide runs at 30 frames a second, this at 60

        case 12 ... 23:
            y = 30;
            /*-fallthrough*/

        case 0 ... 11:
            PD::drawBitmap(91, CentreY + 25, Images::Splash_Arrow);
            break;

        case 24 ... 35:
            y = 31;
            break;

        default: // 36 ... 47:
            y = 32;
            break;

    }

    // At y = 17 the dot sits on the tape's border, so it is not drawn.

    if (y != 17) PD::drawPixel(52, CentreY + y, Palettes::SplashColour::White);

    if (y % 2 == 0) {
        PD::drawBitmap(45, CentreY + 28, Images::Splash_Spindle);
    }

}
