#pragma once

#include "../platform/CHGamePlatform.h"
#include "Constants.h"
#include "Enums.h"


// The original kept its high scores and the sound setting in a Pokitto
// cookie. On CHGame it is a save:: record in flash. saveCookie() only marks
// it changed: flush() writes it, between gfx_wait() and the flush
// (OBS_CH.ino), so the game can call saveCookie() wherever the original did.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("OBS1");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;
		SoundEffects sfx;
		uint16_t score[3];

	private:

		static bool dirty;

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;
			this->sfx = SoundEffects::Both;
			this->reset();

		}

		void reset() {

			this->score[0] = 3;
			this->score[1] = 2;
			this->score[2] = 1;
			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

		// Returns the score's place in the table (0 - 2), or 255 if it has none.
		uint8_t saveScore(uint16_t newScore) {

			for (uint8_t i = 0; i < 3; i++) {

				if (newScore > this->score[i]) {

					for (uint8_t j = 2; j > i; j--) this->score[j] = this->score[j - 1];
					this->score[i] = newScore;
					this->saveCookie();
					return i;

				}

			}

			return 255;

		}

};
