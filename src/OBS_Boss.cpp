#include "OBS.h"
#include "sounds/Sounds.h"
#include "utils/Utils.h"

void Game::moveBoss() {


    // Move Boss ..

    if (PC::frameCount % 2 == 0) {

        switch (this->gameState) {

            case GameState::Game_BossEntering:

                this->boss.setX(this->boss.getX() - 1);
                this->boss.incPathCounter();
                this->boss.setY(Constants::Boss_Top + Constants::Enemy_Path_Medium[this->boss.getPathCounter()]);

                if (this->boss.getX() == Constants::Boss_X) {
                    this->gameState = GameState::Game_Boss;
                }

                break;

            case GameState::Game_Boss:

                this->boss.incPathCounter();
                this->boss.setY(Constants::Boss_Top + Constants::Enemy_Path_Medium[this->boss.getPathCounter()]);

                break;

            case GameState::Game_BossLeaving:

                this->boss.setX(this->boss.getX() + 1);
                this->boss.incPathCounter();
                this->boss.setY(Constants::Boss_Top + Constants::Enemy_Path_Medium[this->boss.getPathCounter()]);
                
                break;

            default:
                break;

        }

    }


    // Boss fires bullet?

    switch (this->gameState) {

        case GameState::Game_BossEntering:
        case GameState::Game_Boss:
            {

                if ((this->boss.getTopHealth() > 0 || this->boss.getBottomHealth() > 0) && (rnd(0, Constants::Boss_Bullet_Random) == 0)) {

                    uint8_t bulletIdx = bossBullets.getInactiveBullet();

                    if (bulletIdx != Constants::Bullet_None) {

                        Bullet &bullet = bossBullets.bullets[bulletIdx];

                        bullet.setY(this->boss.getY() + (this->boss.getTopHealth() > 0 && this->boss.getBottomHealth() > 0 ? (bulletIdx % 2 == 0 ? 8 : 31) : this->boss.getTopHealth() > 0 ? 8 : 31));
                        bullet.setX(Constants::Boss_X);
                        bullet.setDirection(static_cast<Direction>(rnd(static_cast<uint8_t>(Direction::UpLeft), static_cast<uint8_t>(Direction::DownLeft) + 1)));
                        bullet.setActive(true);

                    }

                }

            }
            break;

        default:
            break;

    }

}


void Game::checkBossBulletCollision(Bullet &bullet) {


    // Has the bullet hit a large asteroid?

    Rect bulletRect = bullet.getRect(BulletType::BossBullet);

    for (Asteroid &largeAsteroid : largeAsteroids) {

        if (largeAsteroid.getActive()) {

            Rect asteroidRect = largeAsteroid.getLargeAsteroidRect();

            if (collide(bulletRect, asteroidRect)) {
                bullet.setHitObject(HitObject::LargeAsteroid);
                bullet.setHitCount(1);
                bullet.setMuzzleIndex(0);
                bullet.setX(largeAsteroid.getX() + 17);
            }

        }

    }


    // Has the bullet hit the player?

    Rect playerRect = player.getRect();

    if (collide(bulletRect, playerRect)) {

        bullet.setHitObject(HitObject::Player);
        bullet.setHitCount(1);
        bullet.setMuzzleIndex(0);
        bullet.setX(22);

        if (player.getHealth() > 0)  {

            player.decHealth(5);

                playSoundEffect(SoundEffect::Mini_Explosion);
        
            if (player.getHealth() == 0) this->killPlayer();

        }


            playSoundEffect(SoundEffect::Mini_Explosion);

    }

}


void Game::launchBoss() {

    gameState = GameState::Game_EnemyLeaving;
    gameScreenVars.bossColor = (gameScreenVars.bossColor == BossColor::Green) ? BossColor::Blue : BossColor::Green;

        this->playTheme(Theme::Boss, true);

    for (Enemy &enemy : this->enemies) {

        if (enemy.getX() > Constants::Screen_Width) {

            enemy.setActive(false);
            enemy.setX(Constants::Enemy_OffScreen);

        }
        
    }

    for (Asteroid &largeAsteroid : largeAsteroids) {

        if (largeAsteroid.getX() > Constants::Screen_Width) {

            largeAsteroid.setActive(false);
                
        }
        
    }

    this->boss.reset();

}

    
