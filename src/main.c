#include "raylib.h"
#include "vector.h"
#include "constants.h"

void drawGrid() {
    return;
}

void drawFunction() {
    return;
}

int main() {
    vector points;
    vinit(&points, sizeof(float));
    struct numeric n = init();

    InitWindow(n.SCREEN_WIDTH, n.SCREEN_HEIGHT, "something");
    ToggleFullscreen();
    SetTargetFPS(n.FPS);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}
