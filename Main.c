#include <raylib.h>
#include <stdlib.h>

int main(){

    const int SCREENWIDTH = 600;
    const int SCREENHEIGHT = 800;

    InitWindow(SCREENWIDTH, SCREENHEIGHT, "c holiday game");

    Texture2D cookieplayer = LoadTexture("assets/cookie.png");

    Vector2 Cookieposition = {(float)SCREENWIDTH/2, (float)SCREENHEIGHT/2 + 240};

    Rectangle Snowball1 = {380, 0, 60, 60};

    Rectangle Snowball2 = {300, 0, 60, 60};

    int Speed = 5;

    float cookie_rotation = 0.0f;

    int Snowball1_falling_speed = 10;
    int Snowball2_falling_speed = 8;

    SetTargetFPS(60);
    while (!WindowShouldClose()){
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
        
        // Drawing Mechanic
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Avoid the Snowballs!", 20, 50, 30, BLACK);

        // Bottom land & foliage
        DrawRectangle(0, SCREENHEIGHT - 120, 600, 120, WHITE);
        DrawRectangle(0, SCREENHEIGHT - 90, 600, 120, BROWN);
        // Tree1
        DrawRectangle(50, SCREENHEIGHT - 290, 40, 170, BROWN);
        // DrawTriangle((Vector2){400, 400}, (Vector2){300, 673}, (Vector2){500, 673}, DARKGREEN);
        
        
        // Player cookie and snowballs
        DrawTexturePro(cookieplayer, (Rectangle) {0, 0, cookieplayer.width, cookieplayer.height}, (Rectangle){Cookieposition.x, Cookieposition.y, 100, 100}, (Vector2){50, 50}, cookie_rotation,WHITE);
        DrawCircle(Snowball1.x, Snowball1.y, 30, WHITE);
        DrawCircle(Snowball2.x, Snowball2.y, 30, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}