#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

struct numeric {
    int SCREEN_WIDTH;
    int SCREEN_HEIGHT;

    int x0;
    int y0;

    int FPS;
    float thickness;
    int gap;
    int markerSize;
    float markerThickness;
};

extern struct numeric n;

static inline void numericInit() {
    n.SCREEN_WIDTH = 1920;
    n.SCREEN_HEIGHT = 1080;
    
    n.x0 = n.SCREEN_WIDTH / 2;
    n.y0 = n.SCREEN_HEIGHT / 2;

    n.FPS = 60;
    n.thickness = 4.0f;
    n.gap = 50;
    n.markerSize = 5;
    n.markerThickness = 3.0f;
}

#endif
