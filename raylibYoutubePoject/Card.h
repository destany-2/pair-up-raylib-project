#include "raylib.h"
#pragma once
class Card {
//Things that go inside of the class.
	public:
		Card(const char* backImage, const char* frontImage, Vector2 imagePosition, float scale, int IDnum, int unigueID);
		~Card();
		void Draw(float scaleX, bool shrinking, int selected);
		bool isPressed(Vector2 mousePos, bool mousePressed);
		int CardIDNum();
		int UniqueCardID();
		void FlipCard();
		void ResetCard();
		bool isMatched();
		void isIDMatched(int ID);
		Vector2 GiveSize();
		void ChangePosition(Vector2 newPosition);


	private:
		Vector2 position;
		Texture2D texture;
		Texture2D back;
		Texture2D front;
		int cardID;
		int uCardID;
		bool matched;
		int newW;
		int newL;
	

};
