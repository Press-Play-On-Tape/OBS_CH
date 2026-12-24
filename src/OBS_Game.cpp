#include "OBS.h"
#include "sounds/Sounds.h"
#include "utils/Utils.h"

// Where the high scores are (the Pokitto's 110 x 88 screen, in the middle of 128 x 128).

constexpr int16_t Scores_X = 12;
constexpr int16_t Scores_Y = 36;
constexpr int16_t Warning_X = 33;
constexpr int16_t Warning_Y = 57;

const int8_t xOffsets[] = { -2, 1, 2, 0 };
const int8_t yOffsets[] = { 0, -2, 1, 2 };

void Game::game_Init() {

    for (Asteroid &smallAsteroid : smallAsteroids) {

        smallAsteroid.setX(rnd(Constants::Screen_Width, 256));
        smallAsteroid.setY(rnd(0, Constants::Screen_Height - 8));
        smallAsteroid.setActive(true);
        
    }

    for (Asteroid &largeAsteroid : largeAsteroids) {

        launchLargeAsteroid(largeAsteroid);
        
    }

    for (Enemy &enemy : enemies) {

        launchEnemy(enemy);
        
    }

    // Nothing is left over from the last game ..

    bullets.reset();
    bossBullets.reset();
    boss.reset();
    health.setActive(false);
    particles.reset();
    shockwaves.reset();

    player.reset();
    gameState = GameState::Game;
    this->gameScreenVars.reset();
    PC::setFrameRate(Constants::FrameRate_Start);

}   

void Game::game() {


    // Housekeeping ..

    switch (gameState) {
    
        case GameState::Game:

            // Increase score based on distance travelled ..

            if (PC::frameCount % Constants::ScoreDistance == 0) {

                this->gameScreenVars.score++;
                this->gameScreenVars.distance++;
                this->gameScreenVars.bossCounter--;
                if (this->gameScreenVars.healthCounter > 0) this->gameScreenVars.healthCounter--;

            }

            break;

        default:
            break;

    }


    // Move player ..

    switch (gameState) {
    
        case GameState::Game ... GameState::Game_BossLeaving:
            {


                // Launch a boss ?

                if (gameState == GameState::Game && this->gameScreenVars.bossCounter == 0) {

                    gameScreenVars.resetBossCounter();
                    launchBoss();

                }


                // Launch a Health ?

                if (gameState == GameState::Game && this->gameScreenVars.healthCounter == 0) {

                    gameScreenVars.resetHealthCounter();
                    launchHealth();

                }


                // Move the player up or down ..

                player.setY(player.getY() + static_cast<int8_t>(player.getDirection()));

                if (player.getDirection() == Direction::Up && player.getY() == 0) {
                    player.setDirection(Direction::None);
                }

                if (player.getDirection() == Direction::Down && player.getY() == Constants::Player_Bottom) {
                    player.setDirection(Direction::None);
                }


                // Player fires a bullet ?

                if (PC::buttons.pressedFire()) {
                    
                    uint8_t bulletIdx = bullets.getInactiveBullet();

                    if (bulletIdx != Constants::Bullet_None) {

                        Bullet &bullet = bullets.bullets[bulletIdx];
                        bullet.setActive(true);

                        switch (player.getDirection()) {

                            case Direction::Up:
                                player.setDirection(Direction::Down);
                                break;

                            case Direction::Down:
                                player.setDirection(Direction::Up);
                                break;

                            default:

                                switch (player.getY()) {

                                    case 0:
                                        player.setDirection(Direction::Down);
                                        break;

                                    case Constants::Player_Bottom:
                                        player.setDirection(Direction::Up);
                                        break;

                                    default:
                                        if (rnd(0,2) == 0) {
                                            player.setDirection(Direction::Up);
                                        }
                                        else {
                                            player.setDirection(Direction::Down);
                                        }
                                        break;

                                }

                                break;
                                
                        }

                        bullet.setX(24);
                        bullet.setY(player.getY() + 2);
                        bullet.setMuzzleIndex(8);
                        bullet.setHitObject(HitObject::None);

                            playSoundEffect(SoundEffect::Laser);

                    }

                }


                // Process player bullets (graphics) ..

                for (Bullet &bullet : bullets.bullets) {
                        
                    if (bullet.getHitCount() > 0) {

                        bullet.incHitCount();

                        switch (bullet.getHitObject()) {

                            case HitObject::BossBullet:

                                if (bullet.getHitCount() > 7) {
                                    bullet.reset();
                                }

                                break;

                            default:

                                if (bullet.getHitCount() > 3) {
                                    bullet.reset();
                                }

                                break;

                        }

                    }

                    if (bullet.getX() > 0 && bullet.getHitCount() == 0) {

                        if (bullet.getMuzzleIndex() > 0) {

                            bullet.decMuzzleIndex();

                        }
                        else {

                            bullet.setX(bullet.getX() + 4);

                            if (bullet.getX() >= Constants::Screen_Width) {

                                bullet.reset();

                            }

                        }

                        if (bullet.getActive()) checkBulletCollision(bullet);

                    }

                    if (bullet.getHitObject() == HitObject::LargeAsteroid) {

                        bullet.setX(bullet.getX() - 1);

                    }

                }


                 // Process boss bullets (graphics) ..

                for (Bullet &bullet : bossBullets.bullets) {

                    if (bullet.getActive()) {
                            
                        if (bullet.getHitCount() > 0) {

                            bullet.incHitCount();

                            if (bullet.getHitCount() > 3) {
                                bullet.reset();
                            }

                        }

                        if (bullet.getX() > -4 && bullet.getHitCount() == 0) {

                            switch (bullet.getDirection()) {

                                case Direction::UpLeft:
                                    bullet.setX(bullet.getX() - 2);
                                    bullet.setY(bullet.getY() - 1);
                                    break;

                                case Direction::Left:
                                    bullet.setX(bullet.getX() - 2);
                                    break;

                                case Direction::DownLeft:
                                    bullet.setX(bullet.getX() - 2);
                                    bullet.setY(bullet.getY() + 1);
                                    break;

                                default:
                                    break;

                            }

                            if (bullet.getX() <= -4 || bullet.getY() < -6 || bullet.getY() > Constants::Screen_Height) {

                                bullet.setActive(false);

                            }

                        }

                        if (bullet.getActive()) checkBossBulletCollision(bullet);

                    }

                }

                // Has the player hit an asteroid?

                bool collision = false;
                Rect playerRect = player.getRect();

                for (Asteroid &largeAsteroid : largeAsteroids) {

                    if (largeAsteroid.getActive()) {
                            
                        Rect asteroidRect = largeAsteroid.getLargeAsteroidRect();

                        if (collide(playerRect, asteroidRect)) {

                            if (player.getHealth() > 0)  {

                                player.decHealth(2);

                                    playSoundEffect(SoundEffect::Player_Hit);
                                
                                if (player.getHealth() == 0) this->killPlayer();

                            }

                            collision = true;
                            break;

                        }

                    }

                }

                if (collision) {

                    this->gameScreenVars.offsetCount++;

                    if (this->gameScreenVars.offsetCount > 4) {

                        this->gameScreenVars.offsetCount = 1;

                    }

                    this->gameScreenVars.xOffset = xOffsets[this->gameScreenVars.offsetCount - 1];
                    this->gameScreenVars.yOffset = yOffsets[this->gameScreenVars.offsetCount - 1];
                    

                }
                else {


                    // Has the player hit an enemy ?

                    for (Enemy &enemy : enemies) {

                        if (enemy.getActive()) {

                            Rect enemyRect = enemy.getRect();

                            if (collide(playerRect, enemyRect)) {

                                if (player.getHealth() > 0)  {

                                    player.decHealth(1);
 

                                        playSoundEffect(SoundEffect::Mini_Explosion);
                                
                                    if (player.getHealth() == 0) this->killPlayer();

                                }
                                    
                                collision = true;
                                break;

                            }
        
                        }

                    }

                    if (collision) {

                        this->gameScreenVars.offsetCount++;

                        if (this->gameScreenVars.offsetCount > 4) {

                            this->gameScreenVars.offsetCount = 1;

                        }

                        this->gameScreenVars.xOffset = xOffsets[this->gameScreenVars.offsetCount - 1];
                        this->gameScreenVars.yOffset = yOffsets[this->gameScreenVars.offsetCount - 1];
                        

                    }
                    else {

                        this->gameScreenVars.offsetCount = 0;
                        this->gameScreenVars.xOffset = 0;
                        this->gameScreenVars.yOffset = 0;

                    }

                }


                // Has the player hit a health package?

                if (this->health.getActive()) {

                    Rect healthRect = this->health.getRect();

                    if (collide(playerRect, healthRect)) {

                        this->player.incHealth(rnd(3 * Constants::Health_Factor, 6 * Constants::Health_Factor));
                        this->health.setActive(false);
                        this->explode(this->health.getX() + 5, this->health.getY() + 5, ExplosionSize::Small, this->gameScreenVars.getColor());

                            playSoundEffect(SoundEffect::Health);

                    }

                }

            }

            break;

        case GameState::Score:

            if (this->gameScreenVars.highScoreCounter == 0) {

                if (PC::buttons.pressedFire()) {

                    gameState = GameState::Title_Init;

                }

            }
            else {

                this->gameScreenVars.highScoreCounter--;

            }


            // Clear scores ..

            if (PC::buttons.held(BTN_C)) {

                this->gameScreenVars.clearScores++;

                if (this->gameScreenVars.clearScores == 61) {

                    this->gameScreenVars.clearScores = 0;
                    this->gameScreenVars.scoreIndex = 255;
                    this->gameScreenVars.score = 0;
                    cookie->reset();
                    playSoundEffect(SoundEffect::KeyPress);

                }

            }
            else {

                this->gameScreenVars.clearScores = 0;

            }

            break;

        default:

            break;

    }
  

    // Move and render starfield and asteroids ..

    moveRenderStarfield();
    moveRenderSmallAsteroids(false);
    moveRenderLargeAsteroids(false);
    moveBoss();
    moveEnemies();
    moveHealth();


    switch (gameState) {

        case GameState::Game ... GameState::Game_BossLeaving:
            {

                // Render player ..

                if (player.getHealth() > 0 || player.getExplodeCounter() > 16) {

                    PD::drawBitmap(9 + this->gameScreenVars.xOffset, player.getY() + this->gameScreenVars.yOffset, Images::PlayerShip);
                    PD::drawBitmap(this->gameScreenVars.xOffset, player.getY() + 3 + this->gameScreenVars.yOffset, Images::ShipParticle[PC::frameCount % 8 < 4]);

                }
                
                if (player.updateExplosion()) {
                
                    gameState = GameState::Score;
                    this->gameScreenVars.xOffset = 0;
                    this->gameScreenVars.yOffset = 0;
                    PC::setFrameRate(Constants::FrameRate_Menus);
                    this->gameScreenVars.highScoreCounter = 64;
                    this->gameScreenVars.clearScores = 0;
                    this->gameScreenVars.scoreIndex = cookie->saveScore(this->gameScreenVars.score);
                    this->muteTheme();

                }


                // Render player bullets ..
                
                for (Bullet &bullet : bullets.bullets) {
                                            
                    if (bullet.getX() > 0) {
                            
                        if (bullet.getMuzzleIndex() > 1) {

                            PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() + this->gameScreenVars.yOffset, Images::Muzzle[3 - (bullet.getMuzzleIndex() / 2)]);

                        }
                        else {

                            switch (bullet.getHitCount()) {

                                case 0:
                                    PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() + this->gameScreenVars.yOffset, Images::Bullet);
                                    break;

                                default:

                                    switch (bullet.getHitObject()) {

                                        case HitObject::BossBullet:
                                            PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() - 5 + this->gameScreenVars.yOffset, Images::Hit360[bullet.getHitCount() - 1]);
                                            break;

                                        default:
                                            PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() - 5 + this->gameScreenVars.yOffset, Images::Hit[bullet.getHitCount() - 1]);
                                            break;

                                    }

                                    break;

                            }

                        }

                    }

                }


                // Render boss bullets ..
                
                for (Bullet &bullet : bossBullets.bullets) {
                                            
                    if (bullet.getX() > 0) {

                        switch (bullet.getHitCount()) {

                            case 0:
                                PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() + this->gameScreenVars.yOffset, Images::BossBullet);
                                break;

                            default:
                                PD::drawBitmap(bullet.getX() + this->gameScreenVars.xOffset, bullet.getY() - 5 + this->gameScreenVars.yOffset, Images::Hit[bullet.getHitCount() - 1 + 3]);
                                break;

                        }

                    }

                }


                // Render Boss ..

                // (its arms flash red when they are hit)

                bool renderInRed = false;

                if (this->boss.getExplodeCounter(ExplodeType::Body) == 3 || this->boss.getExplodeCounter(ExplodeType::Body) == 4)                           renderInRed = true;
                if (this->boss.getExplodeCounter(ExplodeType::TopHand) > 0 && (this->boss.getExplodeCounter(ExplodeType::TopHand) / 3) % 2 == 0)            renderInRed = true;
                if (this->boss.getExplodeCounter(ExplodeType::BottomHand) > 0 && (this->boss.getExplodeCounter(ExplodeType::BottomHand) / 3) % 2 == 0)      renderInRed = true;

                switch (this->gameState) {

                    case GameState::Game_BossEntering ... GameState::Game_Boss:

                        if (!renderInRed) {
                            if (this->gameScreenVars.bossColor == BossColor::Blue) {
                                PD::drawBitmap(this->boss.getX(), this->boss.getY(), Images::Bosses_Blue[(PC::frameCount % 32) / 8]);
                            }
                            else {
                                PD::drawBitmap(this->boss.getX(), this->boss.getY(), Images::Bosses_Green[(PC::frameCount % 32) / 8]);
                            }
                        }
                        else {
                            PD::drawBitmap(this->boss.getX(), this->boss.getY(), Images::Boss_Red);
                        }

                        for (uint8_t i = 1; i < 4; i++) {

                            if (this->boss.getTopHealth() >= i) {
                                PD::drawBitmap(this->boss.getX() - (i * 3) + 12, this->boss.getY() + 7, Images::Boss_Health);
                            }

                            if (this->boss.getBottomHealth() >= i) {
                                PD::drawBitmap(this->boss.getX() - (i * 3) + 12, this->boss.getY() + 30, Images::Boss_Health);
                            }

                        }

                        if (this->boss.getExplodeCounter(ExplodeType::TopHand) > 0) this->boss.decExplodeCounter(ExplodeType::TopHand);
                        if (this->boss.getExplodeCounter(ExplodeType::BottomHand) > 0) this->boss.decExplodeCounter(ExplodeType::BottomHand);

                        if (this->boss.getExplodeCounter(ExplodeType::Body) > 0) {

                            PD::drawBitmap(this->boss.getX() + this->boss.getExplodePoint().getX() + this->gameScreenVars.xOffset, 
                                           this->boss.getY() + this->boss.getExplodePoint().getY() - 5 + this->gameScreenVars.yOffset, 
                                           Images::Hit[(this->boss.getExplodeCounter(ExplodeType::Body) - 1) / 3]);
                            this->boss.decExplodeCounter(ExplodeType::Body);
                        
                        }

                        break;


                    default:
                        break;

                }


                // Render the HUD ..

                PD::fillRect(Constants::Screen_Width - 22, Constants::Screen_Height - 7, 22, 7, Colour::Black);

                uint8_t health_Bar = player.getHealth() / Constants::Health_Factor;
                if (health_Bar == 16) health_Bar = 15;

                uint8_t digits[5] = {};
                extractDigits(digits, this->gameScreenVars.score);

                uint8_t location = Constants::Screen_Width - 4;

                for (uint8_t j = 0; j < 5; ++j, location -= 4) {

                    PD::drawBitmap(location, Constants::Screen_Height - 6, Images::Numbers[digits[j]]);

                }

                PD::drawBitmap(Constants::Screen_Width - 44, 0, Images::Shield);
                PD::drawFastHLine(Constants::Screen_Width - 19, 2, health_Bar + 1, Colour::LightGrey);


                // Render health ..

                if (this->health.getActive()) {

                    PD::drawBitmap(this->health.getX(), this->health.getY(), Images::GetHealth[PC::frameCount % 32 < 16]);

                }


                // Render shockwaves and particles ..

                this->renderShockwave();
                this->renderParticles();

            }

            break;

        case GameState::Score:
            {
                PD::drawBitmap(Scores_X, Scores_Y, Images::HighScore);
                PD::print(Scores_X + 12, Scores_Y + 9, "Your Score", Colour::Green);

                if (PC::frameCount % 48 < 24 || this->gameScreenVars.score == 0) {
                    printScore(Scores_X + 85, Scores_Y + 9, this->gameScreenVars.score);
                }

                PD::print(Scores_X + 12, Scores_Y + 22, "Top Scores", Colour::Green);

                if (this->gameScreenVars.scoreIndex != 0 || PC::frameCount % 48 < 24) {
                    this->printScore(Scores_X + 85, Scores_Y + 22, this->cookie->score[0]);
                }

                if (this->gameScreenVars.scoreIndex != 1 || PC::frameCount % 48 < 24) {
                    this->printScore(Scores_X + 85, Scores_Y + 31, this->cookie->score[1]);
                }

                if (this->gameScreenVars.scoreIndex != 2 || PC::frameCount % 48 < 24) {
                    this->printScore(Scores_X + 85, Scores_Y + 40, this->cookie->score[2]);
                }

            }

            break;

        default:

            break;

    }




    // Switch states if all enemies / asteroids have left ..

    bool active = false;

    switch (this->gameState) {

        case GameState::Game_EnemyLeaving:

            for (Enemy &enemy : this->enemies) {

                if (enemy.getActive()) {

                    active = true;

                }
                
            }

            if (PC::frameCount % 64 <= 32) { PD::drawBitmap(Warning_X, Warning_Y, Images::BossWarning); }

            if (!active) { this->gameState = GameState::Game_AsteroidLeaving; }

            break;

        case GameState::Game_AsteroidLeaving:

            for (Asteroid &largeAsteroid : largeAsteroids) {

                if (largeAsteroid.getActive()) {

                    switch (largeAsteroid.getX()) {

                        case Constants::LargeAsteroid_OffScreen + 1 ... 19:
                            break;

                        case 20 ... Constants::Screen_Width - 1:
                            active = true;
                            break;

                        case Constants::Screen_Width ... 1000:
                            largeAsteroid.setActive(false);
                            largeAsteroid.setX(Constants::LargeAsteroid_OffScreen);
                            break;
                            
                    }

                }
                
            }

            if (!active) { 

                this->gameState = GameState::Game_BossEntering; 
                this->boss.setActive(true);
                this->boss.setPathCounter(rnd(0, 20));
                this->boss.setX(Constants::Screen_Width);
                this->boss.setY(Constants::Boss_Top + Constants::Enemy_Path_Medium[this->boss.getPathCounter()]);
                
            }

            if (PC::frameCount % 64 <= 32) { PD::drawBitmap(Warning_X, Warning_Y, Images::BossWarning); }

            break;

        case GameState::Game_BossEntering:

            for (Enemy &enemy : this->enemies) {
                enemy.setActive(false);
            }

            for (Asteroid &largeAsteroid : largeAsteroids) {
                largeAsteroid.setActive(false);
            }

            if (this->boss.getX() > Constants::Boss_X + 8 && PC::frameCount % 64 <= 32) { PD::drawBitmap(Warning_X, Warning_Y, Images::BossWarning); }

            break;

        case GameState::Game_BossLeaving:

            if (this->boss.getX() == Constants::Screen_Width) {

                this->gameState = GameState::Game;
                this->muteTheme();
                this->boss.setActive(false);

            }

            break;

        default:
            break;

    }

}
