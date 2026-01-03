#include "raylib.h"
#include "vector.h"

void drawGrid() {
    return;
}

void drawFunction() {
    return;
}

int main() {
    vector points;
    vinit(&points, sizeof(float));

    InitWindow(1920, 1080, "something");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}
