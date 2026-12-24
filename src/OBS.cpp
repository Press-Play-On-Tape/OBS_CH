#include "OBS.h"
#include "sounds/Sounds.h"
#include "utils/Utils.h"

bool GameCookie::dirty = false;


void Game::setup(GameCookie *cookie) {

    this->cookie = cookie;
    audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]));

}

void Game::loop() {

    PD::clear();
    PC::buttons.pollButtons();

    switch (this->gameState) {

        case GameState::Splash_Init:
            splashScreen_Init();
            splashScreen();
            break;

        case GameState::Splash:
            splashScreen();
            break;

        case GameState::Title_Init:
            title_Init();
            title();
            break;

        case GameState::Title:
            title();
            break;

        case GameState::Game_Init:
            game_Init();
            game();
            break;

        case GameState::Game ... GameState::Score:
            game();
            break;

        default:
            break;

    }

}

