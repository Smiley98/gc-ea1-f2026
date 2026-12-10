#include "raylib.h"
#include "raymath.h"
#include "raygui.h"

struct Mat4
{
    Vector4 col0;
    Vector4 col1;
    Vector4 col2;
    Vector4 col3;
};

void DrawOrientedBoundingBox1(Matrix transform, Vector2 half_extents)
{

}

void DrawOrientedBoundingBox2(Vector2 translation, float rotation, Vector2 half_extents)
{

}

int main()
{
    Matrix matrix = MatrixIdentity();

    InitWindow(800, 800, "Game");
    InitAudioDevice();
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        DrawCircleV(GetMousePosition(), 20.0f, RED);

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
