#pragma once

#include "platform/CHGamePlatform.h"
#include "images/Images.h"
#include "utils/Constants.h"
#include "utils/Enums.h"
#include "utils/Structs.h"
#include "entities/Entities.h"
#include "utils/GameCookie.h"
#include "utils/Palettes.h"


class Game {

    private:

        Point starfield[Constants::StarField_Size];
        Asteroid smallAsteroids[Constants::SmallAsteroid_Size];
        Asteroid largeAsteroids[Constants::LargeAsteroid_Size];
        Enemy enemies[Constants::Enemy_Size];
        Player player;
        Bullets bullets;
        BossBullets bossBullets;
        Boss boss;
        Health health;

        Particles particles;
        Shockwaves shockwaves;

        SplashScreenVars splashScreenVariables;
        TitleScreenVars titleScreenVars;
        GameScreenVars gameScreenVars;
        GameCookie *cookie;

        GameState gameState = GameState::Splash_Init;


    public:

        void setup(GameCookie *cookie);
        void loop();

    private:

        void splashScreen_Init();
        void splashScreen();
        void game_Init();
        void game();
        void title_Init();
        void title();

        void launchLargeAsteroid(Asteroid &asteroid);
        void launchEnemy(Enemy &enemy);
        void launchBoss();
        void launchHealth();

        void moveRenderStarfield();
        void moveRenderSmallAsteroids(bool alternate);
        void moveRenderLargeAsteroids(bool alternate);
        void moveBoss();
        void moveEnemies();
        void moveHealth();
        void checkBulletCollision(Bullet &bullet);
        void checkBossBulletCollision(Bullet &bullet);

        void introText(int16_t y);
        void playTheme(Theme theme, bool loop);
        void muteTheme();
        void playSoundEffect(SoundEffect soundEffect);
        bool collide(Rect rect1, Rect rect2);
        void printScore(uint8_t x, uint8_t y, uint16_t score);


        void switchTheme();
        void killPlayer();
        void explode(int16_t x, int16_t y, ExplosionSize explosionSize, ExplosionColor color);
        void createShockwave(int16_t x, int16_t y, uint8_t maxRadius);
        void renderShockwave();
        void renderParticles();
        uint8_t getBlueShade(uint8_t age);
        uint8_t getRedShade(uint8_t age);

};

