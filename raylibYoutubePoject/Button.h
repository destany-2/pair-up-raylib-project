#include "raylib.h"
#pragma once
class Button {
//Things that go inside of the class.
	public:
		Button(const char* imagePath, Vector2 screenSize, float scale);
		~Button();
		void Draw();
		bool isPressed(Vector2 mousePos, bool mousePressed);
		bool isHovered(Vector2 mouse);
		void DrawHovered();


	private:
		Vector2 screen;
		Vector2 position;
		Texture2D texture;
		Vector2 hoverPosition;


};

