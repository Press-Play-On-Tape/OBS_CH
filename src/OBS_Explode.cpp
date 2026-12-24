#include "OBS.h"
#include "utils/Utils.h"


void Game::explode(int16_t x, int16_t y, ExplosionSize explosionSize, ExplosionColor explosionColor) {

    static const uint8_t sizeMax[] = { 3, 4, 12 };
    static const uint8_t deltaMax[] = { 4, 6, 8 };
    static const uint8_t ageMax[] = { 10, 7, 12 };
    static const uint8_t ageStart[] = { 2, 3, 5 };
    static const uint8_t particlesToLaunch[] = { 20, 30, 75 };
    static const uint8_t shockwaveRadius[] = { 0, 40, 55 };

    const uint8_t s = static_cast<uint8_t>(explosionSize);
    const int16_t delta = deltaMax[s] * Part::One;

    for (uint8_t i = 0; i < particlesToLaunch[s]; i++) {

        uint8_t particleIdx = this->particles.getInactiveParticle();
        if (particleIdx == Constants::Particle_None) break;

        Part &particle = this->particles.particles[particleIdx];

        particle.x = x * Part::One;
        particle.y = y * Part::One;
        particle.deltaX = rnd(-delta, delta + 1);
        particle.deltaY = rnd(-delta, delta + 1);
        particle.age = rnd(0, ageStart[s]);
        particle.maxAge = ageMax[s] + rnd(0, ageMax[s]);
        particle.color = explosionColor;
        particle.size = i > particlesToLaunch[s] / 2 ? Part::One : rnd(Part::One, sizeMax[s] * Part::One + 1);
        particle.active = true;

    }

    if (shockwaveRadius[s] > 0) createShockwave(x, y, shockwaveRadius[s]);

}


void Game::createShockwave(int16_t x, int16_t y, uint8_t maxRadius) {

    uint8_t shockwaveIdx = this->shockwaves.getInactiveShwave();

    if (shockwaveIdx != Constants::Shockwave_None) {

        Shockwave &shockwave = this->shockwaves.shockwaves[shockwaveIdx];

        shockwave.setX(x);
        shockwave.setY(y);
        shockwave.setRadius(3);
        shockwave.setMaxRadius(maxRadius);
        shockwave.setSpeed(3);
        shockwave.setActive(true);
        
    }

}


void Game::renderShockwave() {

    for (Shockwave &shockwave : this->shockwaves.shockwaves) {

        if (shockwave.getActive()) {

            uint8_t color = Colour::White - ((shockwave.getRadius() + 1) / (shockwave.getMaxRadius() / 3));
            if (color < Colour::DarkGrey) color = Colour::DarkGrey;

            PD::drawCircle(shockwave.getX(), shockwave.getY(), shockwave.getRadius(), color);

            shockwave.setRadius(shockwave.getRadius() + shockwave.getSpeed());

            if (shockwave.getRadius() > shockwave.getMaxRadius()) {

                shockwave.setActive(false);

            }

        }

    }
 
}


void Game::renderParticles() {

    for (Part &particle : this->particles.particles) {

        if (!particle.active) continue;

        const uint8_t color = particle.color == ExplosionColor::Blue ? this->getBlueShade(particle.age) : this->getRedShade(particle.age);
        const int16_t x = particle.x / Part::One;
        const int16_t y = particle.y / Part::One;
        const int16_t size = particle.size / Part::One;

        if (size <= 1) {
            PD::drawPixel(x, y, color);
        }
        else {
            PD::fillCircle(x, y, size, color);
        }

        particle.x += particle.deltaX;
        particle.y += particle.deltaY;
        particle.deltaX = particle.deltaX * 65 / 100;
        particle.deltaY = particle.deltaY * 65 / 100;
        particle.age++;

        if (particle.age > particle.maxAge) particle.size -= Part::One / 2;
        if (particle.size < 0) particle.active = false;

    }

}


uint8_t Game::getRedShade(uint8_t age) {

    switch (age) {

        case 0 ... 5:       return Colour::White;
        case 6 ... 7:       return Colour::Yellow;
        case 8 ... 10:      return Colour::Orange;
        case 11 ... 12:     return Colour::Red;
        case 13 ... 15:     return Colour::Plum;
        default:            return Colour::DarkGrey;

    }

}


uint8_t Game::getBlueShade(uint8_t age) {

    switch (age) {

        case 0 ... 5:       return Colour::White;
        case 6 ... 7:       return Colour::LightGrey;
        case 8 ... 10:      return Colour::Blue;
        case 11 ... 12:     return Colour::Lavender;
        default:            return Colour::Navy;

    }

}
