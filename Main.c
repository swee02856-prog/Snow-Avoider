#include <raylib.h>
#include <stdlib.h>

int main(){

    const int SCREENWIDTH = 600;
    const int SCREENHEIGHT = 800;

    InitWindow(SCREENWIDTH, SCREENHEIGHT, "c holiday game");

    Texture2D cookieplayer = LoadTexture("assets/cookie.png");
    Texture2D hearttexture = LoadTexture("assets/heart.png");

    Vector2 Cookieposition = {SCREENWIDTH/2, SCREENHEIGHT/2 + 240};
    Rectangle CookieRect = {Cookieposition.x - 50, Cookieposition.y - 50, 70, 70};

    Rectangle Snowball1 = {380, 0, 60, 60};

    Rectangle Snowball2 = {300, 0, 60, 60};

    int Speed = 5;

    float cookie_rotation = 0.0f;

    int Snowball1_falling_speed = 10;
    int Snowball2_falling_speed = 8;

    int Lives = 3;

    float Time = 0.0f;

    SetTargetFPS(60);
    while (!WindowShouldClose()){
        Time += GetFrameTime();
        // Controls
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
        
        // Drawing Mechanic
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Avoid the Snowballs!", 20, 50, 30, BLACK);
        DrawText(TextFormat("Lives: %d", Lives), 20, 20, 30, BLACK);
        DrawText(TextFormat("Score: %.2f", Time), 20, 80, 30, BLACK);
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

        for(int life = 0; life < Lives; life++){
            DrawTextureEx(hearttexture, (Vector2){20 + life * 40, 150}, 0.0f, 0.05f, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}