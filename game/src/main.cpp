#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"
#include "raygui.h"

int main()
{
    InitWindow(800, 800, "Game");
    InitAudioDevice();
    SetTargetFPS(60);
    DisableCursor();

    Camera camera;
    camera.position = { 6.0f, 4.0f, 8.0f };
    camera.target = Vector3Zeros;
    camera.up = Vector3UnitY;
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Mesh mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Material material = LoadMaterialDefault();
    int scene = 0;

    while (!WindowShouldClose())
    {
        UpdateCamera(&camera, CAMERA_FREE);

        if (IsKeyPressed(KEY_TAB))
        {
            ++scene %= 10;
        }

        Matrix matrix = MatrixIdentity();
        Color color = BLANK;

        if (scene == 0)
        {
            matrix = MatrixTranslate(3.0f, 0.0f, 0.0f);
            color = RED;
        }
        else if (scene == 1)
        {
            matrix = MatrixTranslate(0.0f, 3.0f, 0.0f);
            color = GREEN;
        }
        else if (scene == 2)
        {
            matrix = MatrixTranslate(0.0f, 0.0f, 3.0f);
            color = BLUE;
        }
        else if (scene == 3)
        {
            matrix = MatrixRotateX(GetTime() * 100.0f * DEG2RAD);
            color = RED;
        }
        else if (scene == 4)
        {
            matrix = MatrixRotateY(GetTime() * 100.0f * DEG2RAD);
            color = GREEN;
        }
        else if (scene == 5)
        {
            matrix = MatrixRotateZ(GetTime() * 100.0f * DEG2RAD);
            color = BLUE;
        }
        else if (scene == 6)
        {
            matrix = MatrixRotateZ(GetTime() * 100.0f * DEG2RAD) * MatrixTranslate(0.0f, 0.0f, 3.0f);
            color = BLUE;
        }
        else if (scene == 7)
        {
            matrix = MatrixTranslate(0.0f, 0.0f, 3.0f) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD);
            color = MAGENTA;
        }
        else if (scene == 8)
        {
            float s = (sinf(GetTime()) * 0.5f + 0.5f) * 5.0f;
            matrix = MatrixScale(s, s, s) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD) * MatrixTranslate(3.0f, 0.0f, 0.0f);
            color = MAROON;
        }
        else if (scene == 9)
        {
            float s = (sinf(GetTime()) * 0.5f + 0.5f) * 5.0f;
            matrix = MatrixTranslate(3.0f, 0.0f, 0.0f) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD) * MatrixScale(s, s, s);
            color = VIOLET;
        }
        material.maps[MATERIAL_MAP_DIFFUSE].color = color;

        BeginDrawing();
        ClearBackground(WHITE);
            BeginMode3D(camera);
            DrawGrid(10, 10);
            DrawLine3D(Vector3Zeros, Vector3UnitX * 25.0f, RED);
            DrawLine3D(Vector3Zeros, Vector3UnitY * 25.0f, GREEN);
            DrawLine3D(Vector3Zeros, Vector3UnitZ * 25.0f, BLUE);
            DrawMesh(mesh, material, matrix);
            EndMode3D();
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
