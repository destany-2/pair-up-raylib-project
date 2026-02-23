#include "raylib.h"
#include "button.h"
#include "card.h"
#include "Score.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <random>

/*------------------------------------------------------------------------------------
Matching Card Game
-needs background
-needs way to flip over card
-needs type of matching cards
needs mussic
needs score board
current goal : 4 cards

New goals
12 cards (6 diff) custum made
card anumations
flip
card comes from off screen to get to play area
 sound with that
 randomize card positions
 randomize amound of cards placed down
 Im thinking system that chooses cards 1-6 and a radom amount like 1-12 cards (result has to be even)
 time
//------------------------------------------------------------------------------------*/
typedef enum {
    MENU,
    GAME
} GameState;

void CardFliping(float& scaleX, bool& shrinking) {
    if (shrinking) {
        scaleX -= GetFrameTime() * 4.0f;

        if (scaleX <= 0.0f) {
            scaleX = 0.0f;
            shrinking = false;
        }
    }
    else if (scaleX < 1.0f) {
        scaleX += GetFrameTime() * 4.0f;
        if (scaleX > 1.0f) { scaleX = 1.0f; }
    }
}
//this will be the funciton that will handle all those lines of game logic in each aard flip
void CardPressed(Card cards[], int uniqueID, bool& shrinking, int& selectedForFlip, Sound flip, Vector2& IDPressed) {
        selectedForFlip = cards[uniqueID].UniqueCardID();
        PlaySound(flip);
        shrinking = true;
        cards[uniqueID].FlipCard();
        if (IDPressed.x == 0) {
            IDPressed.x = static_cast<float>(cards[uniqueID].CardIDNum());
        }
        else {
            IDPressed.y = static_cast<float>(cards[uniqueID].CardIDNum());
        }   
}

int main(void) {
    const int screenWidth = 1400;
    const int screenHeight = 800;
    double pauseUntil = 0.0;


    InitAudioDevice();
    InitWindow(screenWidth, screenHeight, "Matching Cards - 1st Raylib Game");
    SetTargetFPS(60);
    Texture2D background = LoadTexture("Graphics/background.jpg");
    Texture2D startBackground = LoadTexture("Graphics/startBackground2.jpg");

    //sound effects and music
    Sound flip = LoadSound("Audio/CardFlip.wav");
    Sound win = LoadSound("Audio/Correct.wav");
    Sound lose = LoadSound("Audio/Lose.wav");
    Music music = LoadMusicStream("Audio/goodForTheGhostAlge.wav");
    PlayMusicStream(music);

    //game menu
    GameState state = MENU;
    bool exitGame = false, gameStart = false;
    Button startButton("Graphics/startButton.png", { screenWidth , screenHeight }, 0.5f);
    Button exitButton("Graphics/exitButton.png", { screenWidth , (screenHeight * 1.5) }, 0.5f);

    //Font for title
    const int titleSize = 100;
    Font myFont = LoadFont("Graphics/zurambi.ttf");
    Vector2 textSize = MeasureTextEx(myFont, "Pair Up!", titleSize, 4);
    Vector2 position;
    position.x = (screenWidth - textSize.x) / 2;
    position.y = (screenHeight - textSize.y) / 6;
    Vector2 textSize2 = MeasureTextEx(myFont, "Pair Up!", titleSize + 10, 4);
    Vector2 position2;
    position2.x = (screenWidth - textSize2.x) / 2;
    position2.y = (screenHeight - textSize2.y) / 6;

    //Custum Color Pallet and Score Board
    Color lightYellow = GetColor(0xFEE49AFF);
    Score score;

    //Game Cards
    const int NUMCARDS = 12;
    const int NUMCARDIDS = NUMCARDS / 2;
    const float scale = 0.15f;
    //making the uniqu IDs for each card
    int uniqueIDs[NUMCARDS];
    for (int i = 0; i < NUMCARDS; i++) {
        uniqueIDs[i] = i;

    }
    Card cards[NUMCARDS] = {
        Card("Graphics/back.png", "Graphics/bunny.png", { 0,0 }, scale, 1, uniqueIDs[0]),
        Card("Graphics/back.png", "Graphics/bunny.png", { 0,0 }, scale, 1, uniqueIDs[1]),
        Card("Graphics/back.png", "Graphics/berry.png", { 0,0 }, scale, 2, uniqueIDs[2]),
        Card("Graphics/back.png", "Graphics/berry.png", { 0,0 }, scale, 2, uniqueIDs[3]),
        Card("Graphics/back.png", "Graphics/clover.png", { 0,0 }, scale, 3, uniqueIDs[4]),
        Card("Graphics/back.png", "Graphics/clover.png", { 0,0 }, scale, 3, uniqueIDs[5]),
        Card("Graphics/back.png", "Graphics/lightBulb.png", { 0,0 }, scale, 4, uniqueIDs[6]),
        Card("Graphics/back.png", "Graphics/lightBulb.png", { 0,0 }, scale, 4, uniqueIDs[7]),
        Card("Graphics/back.png", "Graphics/grapes.png", { 0,0 }, scale, 5, uniqueIDs[8]),
        Card("Graphics/back.png", "Graphics/grapes.png", { 0,0 }, scale, 5, uniqueIDs[9]),
        Card("Graphics/back.png", "Graphics/orange.png", { 0,0 }, scale, 6, uniqueIDs[10]),
        Card("Graphics/back.png", "Graphics/orange.png", { 0,0 }, scale, 6, uniqueIDs[11]),
    };

    Vector2 IDPressed = { 0,0 }, cardSize = cards[0].GiveSize();

    //Play board width and height         
    const float boardWidth = (cardSize.x + 30) * (NUMCARDS / 3.0f);
    const float boardHeight = (cardSize.y) * (NUMCARDS / 4.0f);
    const float boardX = (screenWidth * 1.15 - boardWidth) / 2.0f;
    const float boardY = (screenHeight * 1.3 - boardHeight) / 2.0f;
    Rectangle playBoard = { boardX, boardY, boardWidth, boardHeight };
	

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, (NUMCARDS - 1));
    std::uniform_int_distribution<> sDist(1, NUMCARDIDS);

    std::shuffle(std::begin(uniqueIDs), std::end(uniqueIDs), rd);

    for (int i = 0; i < NUMCARDS; i++) {
        cards[uniqueIDs[i]].ChangePosition(
            { playBoard.x + (i % 4) * (cardSize.x + 30),
            playBoard.y + (i / 4) * (cardSize.y + 10) });
    }



    // card flip function variables
    float scaleX = 1.0f;
    int selectedForFlip = -1;
    bool shrinking = false;



    // Main game loop
    while (!WindowShouldClose()) {

        float dt = GetFrameTime();
        //Get mouse position
        Vector2 mousePosition = GetMousePosition();
        bool mousePressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        bool startBtnHover = startButton.isHovered(mousePosition);
        bool exitBtnHover = exitButton.isHovered(mousePosition);

        if (state == MENU) {
            UpdateMusicStream(music);
            if (IsKeyPressed(KEY_SPACE)) {
                PlaySound(flip);  // Play sound when SPACE is pressed
            }
            if (startButton.isPressed(mousePosition, mousePressed)) {
                state = GAME;
            }
            if (exitButton.isPressed(mousePosition, mousePressed)) {
                break;
            }
        }



        else if (state == GAME) {
            UpdateMusicStream(music);

            if (cards[0].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[0].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);

            }
            if (cards[1].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[1].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[2].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[2].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[3].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[3].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[4].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[4].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[5].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[5].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[6].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[6].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[7].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[7].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[8].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[8].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[9].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[9].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[10].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[10].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }
            if (cards[11].isPressed(mousePosition, mousePressed)) {
                CardPressed(cards, cards[11].UniqueCardID(), shrinking, selectedForFlip, flip, IDPressed);
            }


            //when the wrong card is chosen
            if ((IDPressed.x != IDPressed.y) && (IDPressed.x != 0)) {
                if ((IDPressed.x != 0) && (IDPressed.y != 0)) {
                    if (pauseUntil == 0.0)   // only trigger once
                    {
                        PlaySound(lose);
                        pauseUntil = GetTime() + 0.7;  // pause for 0.7 seconds
                    }
                    if (pauseUntil > 0.0 && GetTime() >= pauseUntil) {
                        for (int i = 0; i < NUMCARDS; i++) {
                            if (!cards[i].isMatched()) {
                                cards[i].ResetCard();



                            }
                        }
                        IDPressed.x = IDPressed.y = 0;
                        pauseUntil = 0.0;;
                    }
                }
            }

            //If winning card is chosen
            if ((IDPressed.x == IDPressed.y) && (IDPressed.x != 0)) {
                score.IncreaseScore(100);
                PlaySound(win);
                for (int i = 0; i < NUMCARDS; i++) {
                    if (cards[i].CardIDNum() == IDPressed.x) {
                        cards[i].isIDMatched(IDPressed.x);
                    }
                }
                if ((IDPressed.x != 0) && (IDPressed.y != 0)) {
                    for (int i = 0; i < NUMCARDS; i++) {
                        if (!cards[i].isMatched()) {
                            cards[i].ResetCard();
                        }
                        IDPressed.x = IDPressed.y = 0;
                    }
                }
            }
            //if (IsKeyPressed(KEY_SPACE)) {
            //    state = MENU;
            //}
        }
        
            

        CardFliping(scaleX, shrinking);

        BeginDrawing();

        if (state == MENU) {
            ClearBackground(RAYWHITE);
            DrawTexture(startBackground, 0, 0, WHITE);

            DrawTextEx(myFont, "Pair Up!", position2, titleSize + 10, 4, BROWN);
            DrawTextEx(myFont, "Pair Up!", position, titleSize, 4, lightYellow);

            if (startBtnHover)
                startButton.DrawHovered();      // hovered color
            else
                startButton.Draw();  // normal color

            if (exitBtnHover)
                exitButton.DrawHovered();      // hovered color
            else
                exitButton.Draw();  // normal color

        }

        if (state == GAME) {
            ClearBackground(RAYWHITE);
            DrawTexture(background, 0, 0, WHITE);

            //DrawRectangleLinesEx(playBoard, 5, RED);

            for (int i = 0; i < NUMCARDS; i++) {
                cards[i].Draw(scaleX, shrinking, selectedForFlip);
            }

            score.Draw(lightYellow);
        }

        EndDrawing();
    }

    UnloadFont(myFont);
    UnloadMusicStream(music);
    UnloadSound(flip);
    UnloadSound(win);
    UnloadSound(lose);
    CloseAudioDevice();
    CloseWindow();


    //--------------------------------------------------------------------------------------

    return 0;
}