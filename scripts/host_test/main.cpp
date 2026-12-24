// Plays O.B.S. on this computer (not the board), pressing the game's own
// buttons. Five parts, each a run of its own (run.sh runs them together):
//
//   menus   the splash, the title and its sound settings, the story, typed
//           out and skipped, and the ship flying in
//   game    a game played by aiming, the shield kept up until everything has
//           been seen, then lost; the high scores, and clearing them
//   boss    the two bosses, one after the other, beaten; then dying to one
//   soak1, soak2   many games of random and aimed presses, one after the other,
//           from two different seeds
//
// Frames go to shots/*.ppm. It stops on any undefined behaviour (UBSan), a
// sprite or colour out of place, or a check that does not hold.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <set>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#include "src/OBS.h"
#include "src/sounds/Sounds.h"
#undef private

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0, audio::sfxById[16] = {}; bool audio::music_ = false;
const audio::Melody *audio::playing_ = nullptr;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }

Game game;
GameCookie cookie;

#define CHECK(x) do { if (!(x)) { printf("CHECK FAILED, frame %u: %s (line %d)\n", chgame.frameCount, #x, __LINE__); exit(3); } } while (0)

// --- the framebuffer --------------------------------------------------------------

void gfx_pixel(int x, int y, uint8_t c) {
    if (c >= 15) { printf("drew colour %d at %d, %d\n", c, x, y); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_circle(int cx, int cy, int r, uint8_t c) {
    for (int x = 0, y = r, d = 1 - r; x <= y; x++) {
        for (int s = 0; s < 8; s++) { int a = s & 4 ? y : x, b = s & 4 ? x : y; gfx_pixel(cx + (s & 1 ? a : -a), cy + (s & 2 ? b : -b), c); }
        if (d < 0) d += 2 * x + 3; else { d += 2 * (x - y) + 5; y--; }
    }
}
void gfx_fillCircle(int cx, int cy, int r, uint8_t c) {
    for (int y = -r; y <= r; y++) for (int x = -r; x <= r; x++) if (x * x + y * y <= r * r + r / 2) gfx_pixel(cx + x, cy + y, c);
}
void glyph(int x, int y, const uint8_t *cols, uint8_t n, uint8_t c) {
    for (int i = 0; i < n; i++) for (int r = 0; r < 8; r++) if (cols[i] >> r & 1) gfx_pixel(x + i, y + r, c);
}
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *, int, uint8_t) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) gfx_pixel(x + col + i, y + r, c);
            col += len;
        }
        if (col > w) { printf("sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    FILE *f = fopen(("shots/" + name + ".ppm").c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

// --- playing ------------------------------------------------------------------------

static void step(uint8_t buttons = 0) {
    chgame.now = buttons;
    chgame.frameCount++;
    game.loop();
    cookie.flush();
    CHECK(game.player.getY() <= Constants::Player_Bottom);
}
static void wait(int n) { while (n--) step(); }
static void tap(uint8_t b) { step(b); step(); }

static void toTitle() {
    CHECK(game.gameState == GameState::Splash_Init || game.gameState == GameState::Splash);
    step();
    wait(60); tap(A_BUTTON);
    CHECK(game.gameState == GameState::Title);
}
static void toGame() {
    if (game.gameState == GameState::Score) { wait(70); tap(A_BUTTON); CHECK(game.gameState == GameState::Title); }
    if (game.gameState != GameState::Title) toTitle();
    for (int i = 0; game.gameState != GameState::Game; i++) { CHECK(i < 1000); tap(A_BUTTON); }
}
static bool playing() { return game.gameState >= GameState::Game && game.gameState <= GameState::Game_BossLeaving; }

static bool inLine(int y, int h) { int b = game.player.getY() + 2; return b + 6 > y && b + 1 < y + h; }

// Fire if there is something worth hitting in line, or to turn away from an asteroid.
static bool aim() {
    if (game.bullets.getInactiveBullet() == Constants::Bullet_None) return false;
    if (game.gameState == GameState::Game_Boss) {
        return game.player.getDirection() == Direction::None || (game.boss.getTopHealth() && inLine(game.boss.getY() + 7, 3)) || (game.boss.getBottomHealth() && inLine(game.boss.getY() + 30, 3));
    }
    int d = (int)game.player.getDirection(), y = game.player.getY();
    for (Asteroid &a : game.largeAsteroids)
        if (a.getActive() && a.getX() > -8 && a.getX() < 45 && d && y + 10 + d * 6 > a.getY() && y + d * 6 < a.getY() + 19) return true;
    for (Enemy &e : game.enemies) if (e.getActive() && e.getX() > 30 && e.getX() < 110 && inLine(e.getY() + 1, 11)) return true;
    return d == 0;
}
static void play() { static bool down; down = !down && aim(); step(down ? A_BUTTON : 0); }

static int partMenus() {
    wait(40); shot("01_Splash"); wait(50); shot("01_Splash_2");
    toTitle();
    wait(100); shot("02_Title");
    CHECK(audio::music_);
    const SoundEffects want[] = { SoundEffects::Music, SoundEffects::SFX, SoundEffects::None, SoundEffects::Both };
    const char *names[] = { "Music", "SFX", "None", "Both" };
    for (int i = 0; i < 4; i++) {
        tap(DOWN_BUTTON); CHECK(cookie.sfx == want[i]); CHECK(audio::music_ == (i == 0 || i == 3));
        shot(std::string("03_Sound_") + names[i]);
    }
    tap(UP_BUTTON); CHECK(cookie.sfx == SoundEffects::None); tap(DOWN_BUTTON);
    GameCookie saved; CHECK(save::load(GameCookie::Magic, GameCookie::Version, saved) && saved.sfx == SoundEffects::Both);

    tap(A_BUTTON); CHECK(!audio::music_); wait(60); shot("04_Scroll"); wait(80);
    for (int i = 0; i < 4; i++) {                       // the story typed out, page by page
        CHECK(game.titleScreenVars.mode == TitleMode::Scenario && game.titleScreenVars.panel == i);
        wait(60); if (i == 0) shot("05_Story_Typing");
        wait(90); shot("05_Story_" + std::to_string(i + 1)); tap(A_BUTTON);
    }
    CHECK(game.titleScreenVars.mode == TitleMode::Scroll_Two);
    wait(50); shot("06_Scroll_Away");
    for (int i = 0; game.titleScreenVars.mode != TitleMode::Entrance; i++) { CHECK(i < 300); step(); }
    wait(15); shot("07_Entrance"); wait(12); CHECK(game.gameState == GameState::Game);

    game.gameState = GameState::Title_Init; wait(3);    // again, skipping
    tap(A_BUTTON); wait(140);
    for (int i = 0; i < 5; i++) { CHECK(game.titleScreenVars.panel <= 3); tap(B_BUTTON); }
    CHECK(game.titleScreenVars.mode == TitleMode::Scroll_Two);
    tap(A_BUTTON); CHECK(game.gameState == GameState::Game);

    game.gameState = GameState::Title_Init; wait(6000);  // left alone: the asteroids keep coming
    int big = 0; for (Asteroid &a : game.largeAsteroids) big += a.getActive();
    CHECK(big == Constants::LargeAsteroid_Size); shot("02_Title_Later");
    return 0;
}

static int partGame() {
    toGame(); wait(2); shot("10_Game_Start");
    int kills = 0, healths = 0; bool lowSeen = false;
    for (long f = 0; f < 30000 && game.gameScreenVars.score < 800; f++) {
        if (!playing()) break;
        if (game.player.getHealth() < 40) game.player.setHealth(60);      // kept going
        int before = game.gameScreenVars.score, h = audio::sfxById[(int)SoundEffect::Health];
        play();
        if (audio::sfxById[(int)SoundEffect::Health] > h) { healths++; shot("15_Health_Taken"); }
        if (game.gameScreenVars.score >= before + 5) { kills++; wait(3); shot("12_Enemy_Shot"); }
        if (f == 300) shot("11_Game");
        if (f == 2500) shot("11_Game_Later");
        for (Bullet &b : game.bullets.bullets) {
            if (b.getMuzzleIndex() == 6) shot("13_Muzzle");
            if (b.getHitObject() == HitObject::LargeAsteroid && b.getHitCount() == 2) shot("13_Asteroid_Hit");
        }
        if (game.health.getActive() && game.health.getX() == 70) shot("14_Health");
        if (game.player.getHealth() < 70 && !lowSeen) { lowSeen = true; shot("16_Shield_Low"); }
    }
    printf("game: score %d, %d enemies shot, %d health taken, up to %d fps\n", game.gameScreenVars.score, kills, healths, chgame.maxFps);
    CHECK(kills > 20); CHECK(chgame.maxFps <= Constants::FrameRate_Max);

    // A health package put in the ship's way: taken, and the shield is full again.
    if (game.gameState == GameState::Game) {
        for (Asteroid &a : game.largeAsteroids) { a.setX(200); a.setY(0); }
        for (Enemy &e : game.enemies) e.setX(250);
        const int taken = audio::sfxById[(int)SoundEffect::Health];
        game.player.setHealth(60); game.player.setDirection(Direction::None);
        game.health.setX(40); game.health.setY(game.player.getY()); game.health.setActive(true);
        for (int i = 0; i < 40 && game.health.getActive(); i++) step();
        CHECK(audio::sfxById[(int)SoundEffect::Health] == taken + 1 && game.player.getHealth() > 100);
        shot("15_Health_Taken");
    }

    uint16_t score = game.gameScreenVars.score;
    game.player.setHealth(1);
    for (int i = 0; game.gameState != GameState::Score; i++) {
        CHECK(i < 20000); play();
        if (game.player.getExplodeCounter() == 12) { shot("17_Ship_Lost"); score = game.gameScreenVars.score; }
    }
    CHECK(cookie.score[0] >= score && game.gameScreenVars.scoreIndex == 0 && cookie.score[1] == 3 && cookie.score[2] == 2);
    CHECK(chgame.fps == Constants::FrameRate_Menus);
    for (int i = 0; i < 48; i++) { step(); if (chgame.frameCount % 48 == 5) shot("18_Scores"); if (chgame.frameCount % 48 == 30) shot("18_Scores_Flash"); }
    for (int i = 0; i < 70; i++) step(START_BUTTON);
    CHECK(cookie.score[0] == 3 && cookie.score[1] == 2 && cookie.score[2] == 1); shot("19_Scores_Cleared");
    wait(2); tap(A_BUTTON); CHECK(game.gameState == GameState::Title);
    return 0;
}

static int partBoss() {
    toGame();
    for (int n = 0; n < 3; n++) {
        bool dying = n == 2; const std::string id = n == 1 ? "Blue" : "Green";
        CHECK(game.gameState == GameState::Game);
        game.gameScreenVars.bossCounter = 1;
        GameState last = GameState::Game; int frames = 0, fight = 0; const int before = game.gameScreenVars.score;
        for (int i = 0; game.gameState == GameState::Game; i++) { CHECK(i < 300); game.player.setHealth(100); play(); }
        CHECK(audio::music_);
        while (playing() && game.gameState != GameState::Game) {
            CHECK(++frames < 12000);
            if (game.gameState != last) { last = game.gameState; printf("  boss %d: state %d after %d frames\n", n, (int)last, frames); }
            if (!dying && game.player.getHealth() < 60) game.player.setHealth(100);
            if (dying && game.gameState == GameState::Game_Boss && game.player.getHealth() > 5) game.player.setHealth(5);
            play();
            if (game.gameState == GameState::Game_AsteroidLeaving && chgame.frameCount % 64 == 10) shot("20_Warning");
            if (game.gameState == GameState::Game_BossEntering && game.boss.getX() == 112) shot("21_Boss_Enters_" + id);
            if (game.gameState == GameState::Game_Boss) {
                CHECK(game.boss.getX() == Constants::Boss_X);
                if (++fight == 60) shot("22_Boss_" + id);
                if (game.boss.getExplodeCounter(ExplodeType::TopHand) == 18 || game.boss.getExplodeCounter(ExplodeType::BottomHand) == 18) shot("23_Boss_Hit_" + id);
                if (game.boss.getExplodeCounter(ExplodeType::Body) == 4) shot("23_Boss_Body_Hit");
                for (Bullet &b : game.bullets.bullets) if (b.getHitObject() == HitObject::BossBullet && b.getHitCount() == 3) shot("24_Bullets_Meet");
            }
            if (game.gameState == GameState::Game_BossLeaving && game.boss.getX() == Constants::Boss_X + 5) shot("25_Boss_Explodes_" + id);
        }
        if (dying) { CHECK(game.gameState == GameState::Score); break; }
        CHECK(game.gameState == GameState::Game && game.gameScreenVars.score >= before + 50 && !audio::music_ && !game.boss.getActive());
        for (int i = 0; i < 300; i++) { game.player.setHealth(100); play(); }
        int enemies = 0; for (Enemy &e : game.enemies) enemies += e.getActive();
        CHECK(enemies >= Constants::Enemy_Size - 2);
    }
    toGame();                   // dying to a boss leaves none of it behind
    CHECK(!game.boss.getActive() && !game.health.getActive());
    return 0;
}

static int partSoak(uint32_t seed) {
    srand(seed);
    toTitle(); rndSeed(seed * 7919); toGame();
    long total[2] = {}, frames[2] = {}; int games[2] = {}, best = 0, bosses = 0;
    GameState last = GameState::Game;
    for (long f = 0; f < 60000; f++) {
        int style = (games[0] + games[1]) & 1;          // 0: aims, 1: presses at random
        if (playing()) {
            frames[style]++;
            if (style) step(rand() % 24 == 0 ? A_BUTTON : 0); else play();
            if (game.gameState == GameState::Game_BossLeaving && last != game.gameState) bosses++;
            last = game.gameState;
        }
        else {
            CHECK(game.gameState == GameState::Score);
            total[style] += game.gameScreenVars.score; games[style]++; best = std::max<int>(best, game.gameScreenVars.score);
            toGame();
        }
    }
    for (int s = 0; s < 2; s++) printf("soak, %s: %d games, average score %ld, %ld frames\n", s ? "random" : "aimed", games[s],
                                       games[s] ? total[s] / games[s] : 0, games[s] ? frames[s] / games[s] : 0);
    printf("soak: best %d, %d bosses beaten, up to %d fps\n", best, bosses, chgame.maxFps);
    CHECK(games[0] >= 3 && games[1] >= 3);
    return 0;
}

int main(int argc, char **argv) {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    std::string part = argc > 1 ? argv[1] : "";
    pal::init(Palettes::Splash);
    cookie.load();
    game.setup(&cookie);
    int r = part == "menus" ? partMenus() : part == "game" ? partGame() : part == "boss" ? partBoss() : part == "soak1" ? partSoak(1) : part == "soak2" ? partSoak(2) : 9;
    printf("%s: done, frame %u\n", part.c_str(), chgame.frameCount);
    return r;
}
