#include "Button.h"
#include "raylib.h"


Button::Button(const char* imagePath, Vector2 screenSize, float scale) {
	//this method to take in imagepath, create an image, resize it and then save to texture variable
	screen = screenSize;
	Image image = LoadImage(imagePath);

	int width = image.width, length = image.height;

	int newW = static_cast<int>(width * scale), newL = static_cast<int>(length * scale);

	ImageResize(&image, newW, newL);
	texture = LoadTextureFromImage(image);

	UnloadImage(image);
	
	position.x = (screenSize.x - texture.width) / 2.0f;
	position.y = (screenSize.y - texture.height) / 2.0f;


}

Button::~Button() {
//this method activates when the porgram is ended and clears the texture in the texture variable
	UnloadTexture(texture);
}

void Button::Draw() {
//This is the raylib command to draw a texture using a Vector to position it

	//Rectangle rect = { position.x + 50, position.y + 50, static_cast<float>(texture.width), static_cast<float>(texture.height) };
	//DrawRectangleRounded(rect, 0.6f, 20, LIGHTGRAY);
	DrawTextureV(texture, position, WHITE);


}

bool Button::isPressed(Vector2 mousePos, bool mousePressed) {
//First a recttagle the shape of the button is placed under it in the same location
//This funciton takes in the variables x, y, width and length
	Rectangle rect = {position.x, position.y, static_cast<float>(texture.width), static_cast<float>(texture.height)};
	if (CheckCollisionPointRec(mousePos, rect) && mousePressed) {
	//this is a function is a raylib funciton that takes in a Vector and checks if it is within the rectangle
		return true;
	} return false;
}
bool Button::isHovered(Vector2 mouse) {
	Rectangle rect = { position.x, position.y, static_cast<float>(texture.width), static_cast<float>(texture.height) };
	return CheckCollisionPointRec(mouse, rect);
}

void Button::DrawHovered() {
	float scale = 1.05f;
	hoverPosition.x = (screen.x - (texture.width * scale)) / 2.0f;
	hoverPosition.y = (screen.y - (texture.height * scale)) / 2.0f;

	DrawTextureEx(texture, hoverPosition, 0.0f, scale, LIGHTGRAY);

}






