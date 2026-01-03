#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"
#include <stddef.h>

struct numeric {
    int SCREEN_WIDTH;
    int SCREEN_HEIGHT;

    int x0;
    int y0;
    float eta;

    int FPS;
    float thickness;
    int gap;
    int markerSize;
    float markerThickness;

    int nanoSecSleepTime;
    int guessCircleRadius;
    size_t defaultGuess;
};

extern struct numeric n;

static inline void numericInit() {
    n.SCREEN_WIDTH = 1920;
    n.SCREEN_HEIGHT = 1080;
    
    n.x0 = n.SCREEN_WIDTH / 2;
    n.y0 = n.SCREEN_HEIGHT / 2;
    n.eta = 0.000001f;

    n.FPS = 60;
    n.thickness = 4.0f;
    n.gap = 50;
    n.markerSize = 5;
    n.markerThickness = 3.0f;

    n.nanoSecSleepTime = 100000000;
    n.guessCircleRadius = 5;
    n.defaultGuess = 100;
}

#endif
