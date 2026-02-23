#include "raylib.h"
#pragma once

class Score {
	public:
		Score() {
			score = amount = 0;
		}
		~Score() {
			score = amount = 0;
		}
		void Draw(Color color) {
			DrawText(TextFormat("Score: %i", score), 10, 10, 60, color);
		}
		void IncreaseScore(int amount) {
			score += amount;
		}
		void DecreaseScore(int amount) {
			score -= amount;
		}
	private:
		int score;
		int amount;
};