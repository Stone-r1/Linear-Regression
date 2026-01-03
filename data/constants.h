#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

struct numeric {
    int SCREEN_WIDTH;
    int SCREEN_HEIGHT;

    int x0;
    int y0;

    int FPS;
};

static inline struct numeric init(void) {
    struct numeric n;
    n.SCREEN_WIDTH = GetScreenWidth();
    n.SCREEN_HEIGHT = GetScreenHeight();
    n.x0 = n.SCREEN_WIDTH / 2;
    n.y0 = n.SCREEN_HEIGHT / 2;
    n.FPS = 60;

    return n;
}

#endif
