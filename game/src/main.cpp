#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"
#include "raygui.h"

int main()
{
    InitWindow(800, 800, "Game");
    InitAudioDevice();
    SetTargetFPS(60);

    int scene = 0;

    float ball_radius = 20.0f;
    Vector2 ball_pos = { 100.0f, 400.0f };
    Vector2 ball_vel = Vector2UnitX * 250.0f;
    Color ball_color = RED;

    Camera camera;
    camera.position = { 6.0f, 4.0f, 8.0f };
    camera.target = Vector3Zeros;
    camera.up = Vector3UnitY;
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    //DisableCursor();
    while (!WindowShouldClose())
    {
        // Update works better when calling DisableCursor() prior
        //UpdateCamera(&camera, CAMERA_FREE);

        if (IsKeyPressed(KEY_TAB))
        {
            ++scene %= 6;
        }

        float dt = GetFrameTime();
        if (scene == 0)
        {
            ball_pos += ball_vel * dt;
            if (ball_pos.x - ball_radius >= GetScreenWidth()) ball_pos.x = 0.0f;
        }
        else if (scene == 1)
        {
            ball_pos += ball_vel * dt;
            if (ball_pos.y - ball_radius >= GetScreenHeight()) ball_pos.y = 0.0f;
        }
        else if (scene == 2)
        {
            ball_pos.x = 400.0f + sinf(GetTime()) * 300.0f;
            ball_pos.y = 400.0f;
        }
        else if (scene == 3)
        {
            ball_pos.x = 400.0f;
            ball_pos.y = 400.0f + sinf(GetTime()) * 300.0f;
        }
        else if (scene == 4)
        {
            ball_pos.x = 400.0f + cosf(GetTime()) * 300.0f;
            ball_pos.y = 400.0f + sinf(GetTime()) * 300.0f;
        }
        else if (scene == 5)
        {
            Vector2 next_pos = ball_pos + ball_vel * dt;
            if (next_pos.x + ball_radius >= GetScreenWidth()  || next_pos.x - ball_radius <= 0.0f) ball_vel.x *= -1.0f;
            if (next_pos.y + ball_radius >= GetScreenHeight() || next_pos.y - ball_radius <= 0.0f) ball_vel.y *= -1.0f;
            ball_pos += ball_vel * dt;
        }

        BeginDrawing();
        ClearBackground(WHITE);
            BeginMode3D(camera);
            DrawGrid(10, 10);
            DrawCube(Vector3Zeros, 1.0f, 1.0f, 1.0f, RED);
            EndMode3D();
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
