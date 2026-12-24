#include "OBS.h"
#include "sounds/Sounds.h"
#include "utils/Utils.h"

// The themes were streamed from the SD card (original/music); here they are
// melodies (src/sounds/Sounds.h).

void Game::playTheme(Theme theme, bool loop) {

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
        case SoundEffects::Both:
            audio::melody(theme == Theme::Main ? Sounds::THEME : Sounds::BOSS, loop);
            break;

        case SoundEffects::SFX:
        case SoundEffects::None:
            this->muteTheme();
            break;

    }

}

void Game::muteTheme() {

    audio::stopMusic();

}


// The sound setting has been changed on the title: save it, and start or stop the theme.

void Game::switchTheme() {

    this->cookie->saveCookie();
    this->playTheme(Theme::Main, true);

}


void Game::playSoundEffect(SoundEffect soundEffect) {

    switch (this->cookie->sfx) {

        case SoundEffects::SFX:
        case SoundEffects::Both:
            audio::sfx(soundEffect);        // Sounds::EFFECTS is in SoundEffect's order
            break;

        default:
            break;

    }

}


// The shield has run out ..

void Game::killPlayer() {

    player.setExplodeCounter(21);
    this->explode(14, player.getY() + 3, ExplosionSize::Medium, this->gameScreenVars.getColor());
    playSoundEffect(SoundEffect::Mini_Explosion);

}


bool Game::collide(Rect rect1, Rect rect2) {

   return !(rect2.x                >= rect1.x + rect1.width  ||
            rect2.x + rect2.width  <= rect1.x                ||
            rect2.y                >= rect1.y + rect1.height ||
            rect2.y + rect2.height <= rect1.y);

 }


// Launch a large Asteroid making sure there is no overlap ..

void Game::launchLargeAsteroid(Asteroid &asteroid) {

    for (uint8_t tries = 0; tries < Constants::Spawn_Tries; tries++) {

        asteroid.setX(Constants::Screen_Width + rnd(0, Constants::Spawn_Range));
        asteroid.setY(rnd(0, Constants::Screen_Height - 18));
        asteroid.setType(rnd(0, 2));
        asteroid.setActive(true);

        Rect asteroid1_Rect = asteroid.getLargeAsteroidRect();

        bool collision = false;

        for (Asteroid &largeAsteroid : largeAsteroids) {

            if (asteroid.getX() != largeAsteroid.getX() || asteroid.getY() != largeAsteroid.getY()) {

                Rect asteroid2_Rect = largeAsteroid.getLargeAsteroidRect();

                if (collide(asteroid1_Rect, asteroid2_Rect)) {

                    collision = true;
                    break;

                }

            }

        }

        if (!collision) break;                    

    }

}


void Game::moveRenderStarfield() {

    static const uint8_t colour[] = { Colour::White, Colour::LightGrey, Colour::DarkGrey };

    for (uint8_t i = 0; i < Constants::StarField_Size; i++) {

        Point &star = this->starfield[i];

        uint8_t frameMultiple = 6 + ((i % 3) * 2);

        if (PC::frameCount % frameMultiple == 0) {

            star.setX(star.getX() - 1);

            if (star.getX() == -1) {
                star.setX(Constants::Screen_Width);
                star.setY(rnd(0, Constants::Screen_Height));
            }

        }

        PD::drawPixel(star.getX() + this->gameScreenVars.xOffset, star.getY() + this->gameScreenVars.yOffset, colour[i % 3]);
        
    }

}

void Game::moveRenderSmallAsteroids(bool alternate) {


    // Move and render small asteroids ..

    for (uint8_t i = 0; i < Constants::SmallAsteroid_Size; i++) {

        Asteroid &smallAsteroid = smallAsteroids[i];

        if (PC::frameCount % 3 == 0) {

            if (smallAsteroid.getX() > Constants::SmallAsteroid_OffScreen) smallAsteroid.setX(smallAsteroid.getX() - 1);
            
            if (smallAsteroid.getX() == Constants::SmallAsteroid_OffScreen) {

                smallAsteroid.setX(Constants::Screen_Width + rnd(0, Constants::Spawn_Range));
                smallAsteroid.setY(rnd(0, Constants::Screen_Height - 8));
                smallAsteroid.setActive(true);

            }

        }

        if (!alternate || (i % 2 == 0)) {

            if (smallAsteroid.getActive()) {
                PD::drawBitmap(smallAsteroid.getX() + this->gameScreenVars.xOffset, smallAsteroid.getY() + this->gameScreenVars.yOffset, Images::SmallAsteroid);
            }

        }
        
    }

}

void Game::moveRenderLargeAsteroids(bool alternate) {

    bool launch = true;

    switch (this->gameState) {

        case GameState::Title:
        case GameState::Game_Init:
        case GameState::Game:
        case GameState::Game_EnemyLeaving:
        case GameState::Game_BossLeaving:
        case GameState::Score:
            break;

        default:
            launch = false;
            break;

    }

    for (uint8_t i = 0; i < Constants::LargeAsteroid_Size; i++) {
    
        Asteroid &largeAsteroid = largeAsteroids[i];

        if (PC::frameCount % 2 == 0) {

            if (largeAsteroid.getX() > Constants::LargeAsteroid_OffScreen) largeAsteroid.setX(largeAsteroid.getX() - 1);

            if (largeAsteroid.getX() == Constants::LargeAsteroid_OffScreen) {

                if (launch) {
                    launchLargeAsteroid(largeAsteroid);
                }
                else {
                    largeAsteroid.setActive(false);
                }

            }

        }

        if (!alternate || (i % 2 == 0)) {

            if (largeAsteroid.getActive()) {

                PD::drawBitmap(largeAsteroid.getX() + this->gameScreenVars.xOffset, largeAsteroid.getY() + this->gameScreenVars.yOffset, Images::BigAsteroid[largeAsteroid.getType()]);

            }

        }
        
    }

}

void Game::launchEnemy(Enemy &enemy) {

    switch (this->gameState) {

        case GameState::Game_Init:
        case GameState::Game:
        case GameState::Game_BossLeaving:
        case GameState::Score:
            break;

        default:
            return;

    }

    for (uint8_t tries = 0; tries < Constants::Spawn_Tries; tries++) {

        enemy.setX(Constants::Screen_Width + rnd(0, Constants::Spawn_Range));
        enemy.setY(rnd(0, Constants::Screen_Height - 42));
        enemy.setPathCount(rnd(6, 12));
        enemy.setMotion(static_cast<Motion>(rnd(0, 2)));
        enemy.setPath(static_cast<Path>(rnd(1, 3)));
        enemy.setActive(true);

        switch (enemy.getPath()) {

            case Path::Large:
                enemy.setYOffset(rnd(0, Constants::Enemy_Range));
                break;

            case Path::Medium:
                enemy.setYOffset(rnd(0, Constants::Enemy_Range + 20));
                break;

            case Path::Small:
                enemy.setYOffset(rnd(0, Constants::Enemy_Range + 40));
                break;
            
        }


        Rect enemy_Rect = enemy.getRect();

        bool collision = false;


        // Check for overlap with large asteroids ..
        
        for (Asteroid &largeAsteroid : largeAsteroids) {

            Rect asteroid_Rect = { largeAsteroid.getX() - 4, largeAsteroid.getY() - 4, 27, 27 };

            if (collide(enemy_Rect, asteroid_Rect)) {

                collision = true;
                break;

            }

        }


        // Check for overlap with other enemies ..
        
        if (!collision) {
            
            for (Enemy &enemy2 : enemies) {

                if (enemy.getX() != enemy2.getX() || enemy.getY() != enemy2.getY()) {

                    Rect enemy_Rect2 = enemy2.getRect();

                    if (collide(enemy_Rect, enemy_Rect2)) {

                        collision = true;
                        break;

                    }

                }

            }

        }

        if (!collision) break;                    

    }

}


void Game::checkBulletCollision(Bullet &bullet) {


    // Has the bullet hit a large asteroid?

    Rect bulletRect = bullet.getRect(BulletType::PlayerBullet);

    for (Asteroid &largeAsteroid : largeAsteroids) {

        if (largeAsteroid.getActive()) {
                
            Rect asteroidRect = largeAsteroid.getLargeAsteroidRect();

            if (collide(bulletRect, asteroidRect)) {

                bullet.setHitObject(HitObject::LargeAsteroid);
                bullet.setHitCount(1);
                bullet.setMuzzleIndex(0);
                bullet.setX(largeAsteroid.getX() - 4);
                return;

            }

        }

    }


    // Has the bullet hit an enemy?

    for (Enemy &enemy : enemies) {

        Rect enemyRect = enemy.getRect();

        if (enemy.getActive() && collide(bulletRect, enemyRect)) {

            bullet.reset();

            enemy.setExplodeCounter(21);
            enemy.setActive(false);
            this->explode(enemy.getX() + 6, enemy.getY() + 6, ExplosionSize::Small, this->gameScreenVars.getColor());
            this->gameScreenVars.score = this->gameScreenVars.score + 5;

            const uint16_t frameRate = Constants::FrameRate_Start + (this->gameScreenVars.score / 24);
            PC::setFrameRate(frameRate < Constants::FrameRate_Max ? frameRate : Constants::FrameRate_Max);

                playSoundEffect(SoundEffect::Mini_Explosion);

            return;

        }

    }


    // Has the bullet hit a boss ?

    if (this->boss.getActive() && this->gameState != GameState::Game_BossLeaving) {


        // Top hand ..

        if (this->boss.getTopHealth() > 0 ) {

            Rect enemyRect = { this->boss.getX(), this->boss.getY() + 7, 4, 3 };

            if (collide(bulletRect, enemyRect)) {

                if (this->boss.getTopHealth() > 0) {

                    this->boss.setTopHealth(this->boss.getTopHealth() - 1);
                    this->boss.setExplodeCounter(ExplodeType::TopHand, 21);

                    bullet.reset();

                    if (this->boss.getTopHealth() == 0 && this->boss.getBottomHealth() == 0) {
                   
                        this->explode(boss.getX() + 10, boss.getY() + 17, ExplosionSize::Large, this->gameScreenVars.getColor());
                        this->gameState = GameState::Game_BossLeaving;
                        this->gameScreenVars.score = this->gameScreenVars.score + 50;

                        this->muteTheme();
                        playSoundEffect(SoundEffect::BossExplosion);

                    }
                    else {
                        this->explode(boss.getX() + 4, boss.getY() + 8, ExplosionSize::Medium, this->gameScreenVars.getColor());
                    }

                        playSoundEffect(SoundEffect::Mini_Explosion);
                                    
                    return;

                }

            }

        }


        // Lower hand ..

        if (this->boss.getBottomHealth() > 0) {

            Rect enemyRect = { this->boss.getX(), this->boss.getY() + 30, 4, 3 };

            if (collide(bulletRect, enemyRect)) {

                if (this->boss.getBottomHealth() > 0) {

                    this->boss.setBottomHealth(this->boss.getBottomHealth() - 1);
                    this->boss.setExplodeCounter(ExplodeType::BottomHand, 21);
                    bullet.reset();

                    if (this->boss.getTopHealth() == 0 && this->boss.getBottomHealth() == 0) {
                   
                        this->explode(boss.getX() + 14, boss.getY() + 17, ExplosionSize::Large, ExplosionColor::Red);
                        this->gameState = GameState::Game_BossLeaving;
                        this->gameScreenVars.score = this->gameScreenVars.score + 50;

                        this->muteTheme();
                        playSoundEffect(SoundEffect::BossExplosion);

                    }
                    else {
                        this->explode(boss.getX() + 4, boss.getY() + 29, ExplosionSize::Medium, ExplosionColor::Red);
                    }

                        playSoundEffect(SoundEffect::Mini_Explosion);

                    return;

                }

            }

        }


        // Upper arm ..

        Rect enemyRect = { this->boss.getX() + 2, this->boss.getY() + 4, 16, 9 };

        if (collide(bulletRect, enemyRect)) {

            this->boss.setExplodeCounter(ExplodeType::Body, 6);
            Point &point = this->boss.getExplodePoint();

            point.setX(enemyRect.x - this->boss.getX());
            point.setY(bullet.getY() - 2 - this->boss.getY());
            bullet.setX(-10);
            bullet.setActive(false);
            return;

        }


        // Lower arm ..

        enemyRect = { this->boss.getX() + 2, this->boss.getY() + 27, 16, 9 };

        if (collide(bulletRect, enemyRect)) {

            this->boss.setExplodeCounter(ExplodeType::Body, 6);
            Point &point = this->boss.getExplodePoint();
            point.setX(enemyRect.x - this->boss.getX());
            point.setY(bullet.getY() - 2 - this->boss.getY());
            bullet.setX(-10);
            bullet.setActive(false);

            return;

        }


        // Body ..

        enemyRect = { this->boss.getX() + 8, this->boss.getY() + 1, 18, 38 };

        if (collide(bulletRect, enemyRect)) {

            this->boss.setExplodeCounter(ExplodeType::Body, 6);
            Point &point = this->boss.getExplodePoint();
            point.setX(enemyRect.x - this->boss.getX());
            point.setY(bullet.getY() - 2 - this->boss.getY());
            bullet.setX(-10);
            bullet.setActive(false);

            return;

        }


        // Has the bullet hit a boss bullet?

        for (Bullet &bossBullet : this->bossBullets.bullets) {

            if (bossBullet.getActive()) {

                Rect bossBulletRect = bossBullet.getRect(BulletType::BossBullet);

                if (collide(bulletRect, bossBulletRect)) {

                    bullet.setHitObject(HitObject::BossBullet);
                    bullet.setHitCount(1);
                    bossBullet.setX(-10);
                    bossBullet.setActive(false);

                    return;

                }

            }

        }

    }


    // Has the bullet hit a health package?

    if (this->health.getActive()) {

        Rect healthRect = this->health.getRect();

        if (collide(bulletRect, healthRect)) {

            bullet.setActive(false);
            bullet.setX(-10);

            this->health.setActive(false);
            this->explode(this->health.getX() + 5, this->health.getY() + 5, ExplosionSize::Small, this->gameScreenVars.getColor());

                playSoundEffect(SoundEffect::Mini_Explosion);

            return;

        }

    }

}

void Game::printScore(uint8_t x, uint8_t y, uint16_t score) {

    uint8_t digits[5] = {};
    extractDigits(digits, score);

    for (uint8_t j = 0; j < 5; ++j) {

        PD::print(x - (j * 5), y, static_cast<char>(48 + digits[j]), Colour::Green);

    }

}

void Game::launchHealth() {

    this->health.setX(Constants::Screen_Width);
    this->health.setY(rnd(0, Constants::Screen_Height - 14));
    this->health.setActive(true);

}

void Game::moveHealth() {

    if (!this->health.getActive()) return;

    this->health.decX();

    if (this->health.getX() <= -14) {
        this->health.setActive(false);
    }
    
}
