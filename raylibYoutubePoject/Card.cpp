#include "Card.h"
#include "raylib.h"
#include <cmath>



Card::Card(const char* backImage, const char* frontImage, Vector2 imagePosition, float scale, int IDnum, int uniqueID) {
	//take two images and save them to the back ang front of the card
	//this method to take in imagepath, create an image, resize it and then save to texture variable
	//for some reason in a vector the imagePath passing isnt working so I changed it to manual for now
	Image image = LoadImage(backImage);

	int width = image.width, length = image.height;

	newW = static_cast<int>(width * scale), newL = static_cast<int>(length * scale);
	ImageResize(&image, newW, newL); 

	back = LoadTextureFromImage(image);


	image = LoadImage(frontImage);

	width = image.width, length = image.height;

	newW = static_cast<int>(width * scale), newL = static_cast<int>(length * scale);
	ImageResize(&image, newW, newL);

	front = LoadTextureFromImage(image);
	UnloadImage(image);

	//assiging the defult of the card to the back image
	texture = back;
	position = imagePosition;
	
	//assiging card ID num
	cardID = (int)IDnum;
	uCardID = (int)uniqueID;
	matched = false;
}

Vector2 Card::GiveSize() {
	Vector2 size = { newW, newL };
	return size;
}

void Card::ChangePosition(Vector2 newPosition) {
	position = newPosition;
}

Card::~Card() {
	//this method activates when the porgram is ended and clears the texture in the texture variable
	UnloadTexture(texture);
	UnloadTexture(back);
	UnloadTexture(front);
}

void Card::Draw(float scaleX, bool shrinking, int selected) {
	if (uCardID == selected) {
		//
	}
	else {
		scaleX = 1.0f;
	}
	//scaleX = 1.0f;
	//This is the raylib command to draw a texture using a Vector to position it
	//DrawTextureV(texture, position, WHITE);
	DrawTexturePro(
		texture,
		{ 0.0f, 0.0f, (float)texture.width, (float)texture.height },
		{ position.x, position.y, texture.width * scaleX, (float)texture.height },
		{ (texture.width * scaleX) / 2.0f, texture.height / 2.0f },
		0.0f,
		WHITE
	);

}

bool Card::isPressed(Vector2 mousePos, bool mousePressed) {
	//First a recttagle the shape of the button is placed under it in the same location
	//This funciton takes in the variables x, y, width and length
	Rectangle rect = { position.x - (texture.width * 1.0f) / 2.0f, // top-left x
	position.y - (float)texture.height / 2.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };

	if (CheckCollisionPointRec(mousePos, rect) && mousePressed) {
		//this is a function is a raylib funciton that takes in a Vector and checks if it is within the rectangle
		return true;
	} return false;
}

int Card::CardIDNum() {
	return cardID;
}
int Card::UniqueCardID() {
	return uCardID;
}

void Card::FlipCard() {
	//this method to make the card the front image of a card
	texture = front;
}

void Card::ResetCard() {
	texture = back;
}

void Card::isIDMatched(int ID) {
	if (cardID == ID) {
		matched = true;
	}
}

bool Card::isMatched() {
	return matched;
}
