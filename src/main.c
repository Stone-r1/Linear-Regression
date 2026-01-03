#include "raylib.h"
#include "vector.h"
#include "constants.h"
#include "guess.h"

#include <stdlib.h>
#include <time.h>
#include <pthread.h>

struct numeric n;

bool inDomainWidth(int x) {
    return (x > n.SCREEN_WIDTH || x < 0 ? false : true);
}

bool inDomainHeight(int y) {
    return (y > n.SCREEN_HEIGHT || y < 0 ? false : true);
}

void drawAxes(Vector2* startHorizontal, Vector2* startVertical, Vector2* endHorizontal, Vector2* endVertical) { 
    DrawLineEx(*startHorizontal, *endHorizontal, n.thickness, BLACK);
    DrawLineEx(*startVertical, *endVertical, n.thickness, BLACK);
}

void drawMarkers() {
    int startX = 0; 
    while (inDomainWidth(abs(n.x0 - startX))) {
        startX += n.gap;
        Vector2 startPos = {n.x0 + startX, n.y0 + n.markerSize};
        Vector2 endPos = {n.x0 + startX, n.y0 - n.markerSize};
        Vector2 startNeg = {n.x0 - startX, n.y0 + n.markerSize};
        Vector2 endNeg = {n.x0 - startX, n.y0 - n.markerSize};

        DrawLineEx(startPos, endPos, n.markerThickness, BLACK);
        DrawLineEx(startNeg, endNeg, n.markerThickness, BLACK);
    }

    int startY = 0;
    while (inDomainHeight(abs(n.y0 - startY))) {
        startY += n.gap;
        Vector2 startPos = {n.x0 - n.markerSize, n.y0 + startY};
        Vector2 endPos = {n.x0 + n.markerSize, n.y0 + startY};
        Vector2 startNeg = {n.x0 - n.markerSize, n.y0 - startY};
        Vector2 endNeg = {n.x0 + n.markerSize, n.y0 - startY};

        DrawLineEx(startPos, endPos, n.markerThickness, BLACK);
        DrawLineEx(startNeg, endNeg, n.markerThickness, BLACK);
    }
}

void drawGrid() {    
    Vector2 startHorizontal = {0, n.y0};
    Vector2 startVertical = {n.x0, 0};
    Vector2 endHorizontal = {n.SCREEN_WIDTH, n.y0};
    Vector2 endVertical = {n.x0, n.SCREEN_HEIGHT};

    drawAxes(&startHorizontal, &startVertical, &endHorizontal, &endVertical);
    drawMarkers();
}

void generateFunctionPoints(vector* vec) {
    float xMin = -n.x0;
    float xMax = n.SCREEN_WIDTH - n.x0;

    for (float x = xMin; x <= xMax; x += 1.0f) {
        float y = 5 * x + 10; // REFACTOR ME

        if (y < -n.y0 || y > n.SCREEN_HEIGHT - n.y0) {
            continue;
        }

        Vector2 pair = {x, y};
        push_back(vec, &pair);
    }
}

void drawFunction(vector* vec) {
    if (vec->size < 2) return;

    for (size_t i = 0; i < vec->size - 1; i++) {
        Vector2 p1 = *(Vector2*)vget(vec, i);
        Vector2 p2 = *(Vector2*)vget(vec, i + 1);

        float screenX1 = n.x0 + p1.x;
        float screenY1 = n.y0 - p1.y;
        float screenX2 = n.x0 + p2.x;
        float screenY2 = n.y0 - p2.y;

        Vector2 point1 = {screenX1, screenY1};
        Vector2 point2 = {screenX2, screenY2};

        if (inDomainWidth(screenX1) && inDomainHeight(screenY1) &&
            inDomainWidth(screenX2) && inDomainHeight(screenY2)) {
            DrawLineEx(point1, point2, n.thickness, RED);
        }
    }
}

int main(int argc, char* argv[]) {
    size_t defaultGuessNum = n.defaultGuess;
    if (argc > 1) {
        defaultGuessNum = (size_t)atoi(argv[1]);
        if (defaultGuessNum == 0) {
            defaultGuessNum = n.defaultGuess;
        }
    }

    vector points;
    guessSys sys;
    srand(time(NULL));

    vinit(&points, sizeof(Vector2));
    numericInit();

    InitWindow(n.SCREEN_WIDTH, n.SCREEN_HEIGHT, "");
    SetTargetFPS(n.FPS);

    generateFunctionPoints(&points);

    guessInit(&sys, defaultGuessNum, &points);
    guessStart(&sys);
    
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            drawGrid();
            drawFunction(&points);
            guessDraw(&sys); 
        EndDrawing();
    }

    guessStop(&sys);
    CloseWindow();
}
