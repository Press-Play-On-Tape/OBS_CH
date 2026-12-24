#include "OBS.h"
#include "utils/Utils.h"

// Where things are (the Pokitto's 110 x 88 screens, in the middle of 128 x 128).

constexpr int16_t Title_X = 33;
constexpr int16_t Title_Y = 45;
constexpr int16_t Sound_X = 112;
constexpr int16_t Sound_Y = 121;
constexpr int16_t Scenario_X = 12;
constexpr int16_t Scenario_Y = 39;
constexpr int16_t Text_X = 20;
constexpr uint8_t Scroll = Constants::Screen_Height;        // rows scrolled between the title and the story


const uint8_t textLengths[] = { 50, 51, 54, 61 };

const uint8_t IntroText_00[] = {    
    4,'Y','o','u','r',' ','s','h','i','p',' ','h','a','s',' ','b','e','e','n',
    7,'d','a','m','a','g','e','d',' ','b','y',' ','s','o','m','e',
    14,'s','p','a','c','e',' ','d','e','b','r','i','s','.','.',
    };

const uint8_t IntroText_01[] = {
    10,'.','.','t','h','e',' ','s','t','e','e','r','i','n','g',' ','i','s',
    3,'b','r','o','k','e','n',' ','a','n','d',' ','y','o','u',' ','c','a','n',
    18,'n','o','t',' ','n','a','v','i','g','a','t','e','.',
};

const uint8_t IntroText_02[] = {
    7,'Y','o','u',' ','d','i','s','c','o','v','e','r',' ','t','h','a','t',
    6,'b','y',' ','f','i','r','i','n','g',' ','t','h','e',' ','l','a','s','e','r',
    11,'y','o','u',' ','c','a','n',' ','s','t','e','e','r','.','.',
};

const uint8_t IntroText_03[] = {
    3,'.','.','s','o','r','t',' ','o','f','!',' ','A','v','o','i','d',' ','t','h','e',
    1,'a','s','t','e','r','o','i','d','s',' ','a','n','d',' ','e','n','e','m','y',
    4,'s','h','i','p','s',' ','a','n','d',' ','f','l','y',' ','h','o','m','e','.',
};

const uint8_t * const IntroTexts[] = { IntroText_00, IntroText_01, IntroText_02, IntroText_03 }; 

const uint8_t Spacing_Lower[] = {
    5,5,5,5,5,5,5,5,2,5,5,2,6,5,5,5,5,4,5,4,5,5,5,5,5,5
//  a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z
};

const uint8_t Spacing_Upper[] = {
    5,5,5,5,5,5,5,5,3,5,5,3,6,5,5,5,5,4,5,4,5,5,5,5,5,5
//  a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z
};

// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title_Init() {

    gameState = GameState::Title;

    for (Asteroid &smallAsteroid : this->smallAsteroids) {

        smallAsteroid.setX(rnd(0, 256));
        smallAsteroid.setY(rnd(0, 96));
        smallAsteroid.setActive(true);
        
    }

    for (Asteroid &largeAsteroid : this->largeAsteroids) {

        this->launchLargeAsteroid(largeAsteroid);
        
    }

    for (Point &star : this->starfield) {

        star.setX(rnd(0, Constants::Screen_Width));
        star.setY(rnd(0, Constants::Screen_Height));
        
    }

    titleScreenVars.reset();
    player.reset();
    PC::setFrameRate(Constants::FrameRate_Menus);

        this->playTheme(Theme::Main, true);
}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title() {
    
    if (PC::buttons.pressedABC()) {

        switch (titleScreenVars.mode) {

            case TitleMode::OBS:

                    muteTheme();

                titleScreenVars.mode = TitleMode::Scroll_One;
                titleScreenVars.counter = Scroll;
                break;

            case TitleMode::Scroll_One:
                titleScreenVars.mode = TitleMode::Scenario;
                titleScreenVars.counter = Scroll;
                break;

            case TitleMode::Scroll_Two:
                gameState = GameState::Game_Init; 
                break;

            default:
                break;

        }

    }

    // Move and render starfield ..

    moveRenderStarfield();

    switch (titleScreenVars.mode) {

        case TitleMode::OBS:

            if (PC::buttons.pressed(BTN_UP)) {

                this->cookie->sfx--;
                this->switchTheme();

            }

            if (PC::buttons.pressed(BTN_DOWN)) {

                this->cookie->sfx++;
                this->switchTheme();

            }

            this->moveRenderSmallAsteroids(true);
            this->moveRenderLargeAsteroids(true);


            PD::drawBitmap(Title_X, Title_Y, Images::Title);

            for (uint8_t i = 0; i < Constants::SmallAsteroid_Size; i++) {

                Asteroid &smallAsteroid = smallAsteroids[i];

                if (smallAsteroid.getActive()) {

                    if (i % 2 == 1) {
                        PD::drawBitmap(smallAsteroid.getX(), smallAsteroid.getY(), Images::SmallAsteroid);
                    }

                }
                
            }

            for (uint8_t i = 0; i < Constants::LargeAsteroid_Size; i++) {
            
                Asteroid &largeAsteroid = largeAsteroids[i];

                if (largeAsteroid.getActive()) {
                                
                    if (i % 2 == 1) {
                        PD::drawBitmap(largeAsteroid.getX(), largeAsteroid.getY(), Images::BigAsteroid[largeAsteroid.getType()]);
                    }

                }
                    
            }            

            PD::drawBitmap(Sound_X, Sound_Y, Images::Sounds[static_cast<uint8_t>(this->cookie->sfx)]);

            break;

        case TitleMode::Scroll_One:

            titleScreenVars.counter--;
            PD::drawBitmap(Title_X, Title_Y - (Scroll - titleScreenVars.counter), Images::Title);
            PD::drawBitmap(Scenario_X, Scenario_Y + titleScreenVars.counter, Images::Scenario);

            if (titleScreenVars.counter == 0) {

                titleScreenVars.mode = TitleMode::Scenario;

            }

            break;

        case TitleMode::Scenario:

            PD::drawBitmap(Scenario_X, Scenario_Y, Images::Scenario);

            if (titleScreenVars.index < textLengths[titleScreenVars.panel] && PC::frameCount % 6 == 0) {
                
                    playSoundEffect(SoundEffect::KeyPress);

            }

            introText(Scenario_Y);

            break;

        case TitleMode::Scroll_Two:

            titleScreenVars.panel = 3;
            titleScreenVars.counter--;

            PD::drawBitmap(Scenario_X, Scenario_Y - (Scroll - titleScreenVars.counter), Images::Scenario);
            introText(Scenario_Y - (Scroll - titleScreenVars.counter));

            if (titleScreenVars.counter == 0) {

                titleScreenVars.mode = TitleMode::Entrance;
                titleScreenVars.counter = 0;

            }

            break;

        case TitleMode::Entrance:

            titleScreenVars.counter++;
            PD::drawBitmap(-16 + titleScreenVars.counter, player.getY(), Images::PlayerShip);
            PD::drawBitmap(-25 + titleScreenVars.counter, player.getY() + 3, Images::ShipParticle[PC::frameCount % 8 < 4]);

            if (titleScreenVars.counter == 25) {

                gameState = GameState::Game_Init;

            }

            break;

    }

}


void Game::introText(int16_t y) {

    uint8_t line = 0;
    uint8_t x = 0;

    for (uint8_t i = 0; i < titleScreenVars.index; i++) {

        uint8_t c = IntroTexts[titleScreenVars.panel][i];

        switch (c) {

            case 0 ... 31:
                line++;
                x = 0 + c;
                break;

            case ' ':
                x = x + 3;
                // x = x + 4;
                break;
            
            default:
                PD::print(Text_X + x, y + (line * 10), static_cast<char>(c), Colour::Green);

                switch (c) {

                    case 'A' ... 'Z':
                        x = x + Spacing_Upper[c - 'A'];
                        break;

                    case 'a' ... 'z':
                        x = x + Spacing_Lower[c - 'a'];
                        break;

                    case '.':
                        x = x + 3;
                        break;
                
                    default:
                        x = x + 5;
                        break;
                }

                break;

        }
        
    }

    if (titleScreenVars.index < textLengths[titleScreenVars.panel] && PC::frameCount % 2 == 0) {

        titleScreenVars.index++;

    }

    if (PC::buttons.pressedABC()) {

        if (titleScreenVars.skipTypewriter || titleScreenVars.index == textLengths[titleScreenVars.panel]) {

            // On to the next page: typed out, or whole once one has been skipped ..

            titleScreenVars.panel++;

            if (titleScreenVars.panel == 4) {
                titleScreenVars.panel = 3;
                titleScreenVars.mode = TitleMode::Scroll_Two;
                titleScreenVars.counter = Scroll;
            }

            titleScreenVars.index = (titleScreenVars.skipTypewriter || titleScreenVars.mode == TitleMode::Scroll_Two) ? textLengths[titleScreenVars.panel] : 0;

        }
        else {

            titleScreenVars.skipTypewriter = true;
            titleScreenVars.index = textLengths[titleScreenVars.panel];

        }

    }

}
