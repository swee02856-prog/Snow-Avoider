#include <raylib.h>
#include <stdlib.h>
#include <stdbool.h>

int main(){

    const int SCREENWIDTH = 600;
    const int SCREENHEIGHT = 800;

    InitWindow(SCREENWIDTH, SCREENHEIGHT, "c holiday game");

    Texture2D cookieplayer = LoadTexture("assets/cookie.png");
    Texture2D hearttexture = LoadTexture("assets/heart.png");
    Texture2D chocolatetexture = LoadTexture("assets/chocolate.png");
    Texture2D HotChocolateTexture = LoadTexture("assets/HotChocolate.png");
    Vector2 Cookieposition = {SCREENWIDTH/2, SCREENHEIGHT/2 + 240};
    Rectangle CookieRect = {Cookieposition.x - 50, Cookieposition.y - 50, 70, 70};

    Rectangle Snowball1 = {380, 0, 60, 60};

    Rectangle Snowball2 = {300, 0, 60, 60};
    Rectangle Chocolate = {200, 0, 60, 60};
    Rectangle HotChocolate = {100, 0, 60, 60};

    int Speed = 5;

    float cookie_rotation = 0.0f;

    int Snowball1_falling_speed = 10;
    int Snowball2_falling_speed = 8;
    int chocolate_count = 0;
    int chocolate_falling_speed = 6;
    int hot_chocolate_falling_speed = 7;

    int Lives = 3;

    float Time = 0.0f;

    Color currentsky = (Color){10, 10, 10, 255};

    bool GameStart = false;
    bool GameSettings = false;
    bool WhiteSky = false;
    Color CurrentTextColor = WHITE;

    SetTargetFPS(60);
    while (!WindowShouldClose()){
        BeginDrawing();
        Time += GetFrameTime();
        if (GameSettings){
            // Settings
            if (WhiteSky){
                currentsky = RAYWHITE;
                CurrentTextColor = BLACK;
            } else {
                currentsky = (Color){10, 10, 10, 255};
                CurrentTextColor = WHITE;
            }
            ClearBackground(currentsky);
            DrawText("Settings Menu", SCREENWIDTH/2 - 120, SCREENHEIGHT/2 - 50, 40, CurrentTextColor);
            DrawText("Press B to go back", SCREENWIDTH/2 - 120, SCREENHEIGHT/2 + 20, 20, CurrentTextColor);
            DrawText("Press K to toggle sky background", SCREENWIDTH/2 - 120, SCREENHEIGHT/2 + 50, 20, CurrentTextColor);
            EndDrawing();
            if (IsKeyPressed(KEY_B)){
                GameSettings = false;
            }
            if (IsKeyPressed(KEY_K)){
                // Toggle sky background logic here
                WhiteSky = !WhiteSky;
            }
            continue;
        }
        else if (!GameStart){
            ClearBackground(currentsky);
            DrawText("Press ENTER to Start", SCREENWIDTH/2 - 170, SCREENHEIGHT/2 - 20, 30, GREEN);
            DrawText("Press S for Settings", SCREENWIDTH/2 - 170, SCREENHEIGHT/2 + 20, 30, CurrentTextColor);
            
            if (IsKeyPressed(KEY_ENTER)){
                GameStart = true;
            }
            if (IsKeyPressed(KEY_S)){
                GameSettings = true;
            }
            EndDrawing();
            continue;
        }
        else{
            if (Lives <= 0){
                // Game over logic
                ClearBackground(currentsky);
                DrawText("Game Over", SCREENWIDTH/2 - 100, SCREENHEIGHT/2 - 50, 40, RED);
                DrawText("Press R to Restart", SCREENWIDTH/2 - 100, SCREENHEIGHT/2 + 20, 20, CurrentTextColor);
                EndDrawing();
                if (IsKeyPressed(KEY_R)){
                    GameStart = true;
                    Lives = 3;
                    Time = 0.00f;
                    Snowball1.y = 0;
                    Snowball2.y = 0;
                    Chocolate.y = 0;
                    HotChocolate.y = 0;
                    cookie_rotation = 0.0f;
                    Cookieposition.x = SCREENWIDTH/2;
                    Cookieposition.y = SCREENHEIGHT/2 + 240;
                }
                continue;
            }
            else {

                if(IsKeyPressed(KEY_TAB)){
                    GameSettings = true;
                }

                // Player Controls
                if (IsKeyDown(KEY_D)) {
                    Cookieposition.x += Speed;
                    cookie_rotation += 3.0;
                }
                if (IsKeyDown(KEY_A)){
                    Cookieposition.x -= Speed;
                    cookie_rotation -= 3.0;
                } 
                
                // Object falling
                Snowball1.y += Snowball1_falling_speed;
                if (Snowball1.y >= 800){
                    Snowball1.y = -Snowball1.height;
                    Snowball1.x = rand() % SCREENWIDTH;
                    Snowball1_falling_speed = rand() % 5 + 9;
                }

                Snowball2.y += Snowball2_falling_speed;
                if (Snowball2.y >= 800){
                    Snowball2.y = -Snowball2.height;
                    Snowball2.x = rand() % SCREENWIDTH;
                    Snowball2_falling_speed = rand() % 5 + 9;
                }
                if (Lives < 3){
                    Chocolate.y += chocolate_falling_speed;
                    if (Chocolate.y >= 800){
                        Chocolate.y = -Chocolate.height;
                        Chocolate.x = rand() % SCREENWIDTH;
                        chocolate_falling_speed = rand() % 5 + 6;
                    }
                }
                else {
                    Chocolate.y = 900;
                }

                HotChocolate.y += hot_chocolate_falling_speed;
                if (HotChocolate.y >= 800){
                    HotChocolate.y = -HotChocolate.height;
                    HotChocolate.x = rand() % SCREENWIDTH;
                    hot_chocolate_falling_speed = rand() % 5 + 7;
                }
                
                // Border
                if(Cookieposition.x >= SCREENWIDTH - 50){
                    Cookieposition.x = SCREENWIDTH - 50;
                }
                else if (Cookieposition.x <= 50){
                    Cookieposition.x = 50;
                }
                // Update cookie collision rect
                CookieRect.x = Cookieposition.x - 50;
                CookieRect.y = Cookieposition.y - 50;

                // Snowball collision detection
                if(CheckCollisionRecs(CookieRect, Snowball1)){
                    Lives--;
                    Snowball1.y = -Snowball1.height;
                    Snowball1.x = rand() % SCREENWIDTH;
                    Snowball1_falling_speed = rand() % 5 + 9;
                }
                if(CheckCollisionRecs(CookieRect, Snowball2)){
                    Lives--;
                    Snowball2.y = -Snowball2.height;
                    Snowball2.x = rand() % SCREENWIDTH;
                    Snowball2_falling_speed = rand() % 5 + 9;
                }
                
                // Chocolate collision detection
                if(CheckCollisionRecs(CookieRect, Chocolate)){
                    chocolate_count++;
                    Lives++;
                    Chocolate.y = -Chocolate.height;
                    Chocolate.x = rand() % SCREENWIDTH;
                    chocolate_falling_speed = rand() % 5 + 6;
                }

                // Hot Chocolate collision detection
                if(CheckCollisionRecs(CookieRect, HotChocolate)){
                    Speed += 0.5;
                    HotChocolate.y = -HotChocolate.height;
                    HotChocolate.x = rand() % SCREENWIDTH;
                    hot_chocolate_falling_speed = rand() % 5 + 7;
                }
        }
        // Drawing Mechanic
        BeginDrawing();
        ClearBackground(currentsky);
        DrawText("Avoid the Snowballs!", 20, 50, 30, CurrentTextColor);
        DrawText(TextFormat("Lives: %d", Lives), 20, 20, 30, CurrentTextColor);
        DrawText(TextFormat("Score: %.2f", Time), 20, 80, 30, CurrentTextColor);
        DrawFPS(20, 110);

        // Bottom land & foliage
        DrawRectangle(0, SCREENHEIGHT - 120, 600, 120, WHITE);
        DrawRectangle(0, SCREENHEIGHT - 90, 600, 120, BROWN);
        // Tree1
        DrawRectangle(50, SCREENHEIGHT - 290, 40, 170, BROWN);
        DrawTriangle((Vector2){70, 400}, (Vector2){-30, 520}, (Vector2){170, 520}, DARKGREEN);
        DrawTriangle((Vector2){70, 320}, (Vector2){-30, 440}, (Vector2){170, 440}, DARKGREEN);
        DrawTriangle((Vector2){70, 240}, (Vector2){-30, 360}, (Vector2){170, 360}, DARKGREEN);

        // Tree2
        DrawRectangle(350, SCREENHEIGHT - 290, 40, 170, BROWN);
        DrawTriangle((Vector2){370, 450}, (Vector2){270, 570}, (Vector2){470, 570}, DARKGREEN);
        DrawTriangle((Vector2){370, 370}, (Vector2){270, 490}, (Vector2){470, 490}, DARKGREEN);
        DrawTriangle((Vector2){370, 290}, (Vector2){270, 410}, (Vector2){470, 410}, DARKGREEN);
        
        // Tree3
        DrawRectangle(550, SCREENHEIGHT - 290, 40, 170, BROWN);
        DrawTriangle((Vector2){570, 400}, (Vector2){470, 520}, (Vector2){670, 520}, DARKGREEN);
        DrawTriangle((Vector2){570, 320}, (Vector2){470, 440}, (Vector2){670, 440}, DARKGREEN);
        DrawTriangle((Vector2){570, 240}, (Vector2){470, 360}, (Vector2){670, 360}, DARKGREEN);
        
        // Player cookie and snowballs
        DrawTexturePro(cookieplayer, (Rectangle) {0, 0, cookieplayer.width, cookieplayer.height}, (Rectangle){Cookieposition.x, Cookieposition.y, 100, 100}, (Vector2){50, 50}, cookie_rotation,WHITE);
        DrawCircle(Snowball1.x, Snowball1.y, 30, WHITE);
        DrawCircle(Snowball2.x, Snowball2.y, 30, WHITE);
        DrawTextureEx(chocolatetexture, (Vector2){Chocolate.x, Chocolate.y}, 0.0f, 0.1f, WHITE);
        DrawTextureEx(HotChocolateTexture, (Vector2){HotChocolate.x, HotChocolate.y}, 0.0f, 2.5f, WHITE);
        for(int life = 0; life < Lives; life++){
            DrawTextureEx(hearttexture, (Vector2){20 + life * 40, 150}, 0.0f, 0.05f, WHITE);
        }
    }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}