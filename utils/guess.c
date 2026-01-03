#define _POSIX_C_SOURCE 199309L
#include "guess.h"
#include "constants.h"
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

static void* guessWorker(void* arg) {
    guessSys* sys = (guessSys*)arg;
    size_t idx = 0;

    while(sys->running && idx < sys->size) {
        float sumK = 0.0f;
        float sumB = 0.0f;

        for (size_t i = 0; i < sys->points->size; i++) {
            Vector2 p = *(Vector2*)vget(sys->points, i);
            float x = p.x;
            float y = p.y;

            float guessedY = sys->overall.k * x + sys->overall.b;
            float error = (guessedY - y);

            sumK += x * error * 2;
            sumB += error * 2;
        }

        sumK /= sys->points->size;
        sumB /= sys->points->size;

        sys->overall.k -= n.eta * sumK;
        sys->overall.b -= n.eta * sumB;

        pthread_mutex_lock(&sys->mutexes[idx]);
        sys->array[idx].k = sys->overall.k;
        sys->array[idx].b = sys->overall.b;
        sys->array[idx].x = (float)(rand() % (n.x0 + n.x0 - 1) - n.x0); 
        pthread_mutex_unlock(&sys->mutexes[idx]);

        sys->lastIndex = idx;
        idx++;

        struct timespec ts = {0, n.nanoSecSleepTime};
        nanosleep(&ts, NULL);
    }

    return NULL;
}

void guessInit(guessSys* sys, size_t guesses, vector* vec) {
    sys->size = guesses;
    sys->lastIndex = 0;
    sys->running = 0;
    sys->overall.k = 0.0f;
    sys->overall.b = 0.0f;

    sys->array = malloc(sizeof(guess) * guesses);
    sys->mutexes = malloc(sizeof(pthread_mutex_t) * guesses);
    sys->points = vec;

    for (size_t i = 0; i < guesses; i++) {
        sys->array[i].k = 0.0f;
        sys->array[i].b = 0.0f;
        pthread_mutex_init(&sys->mutexes[i], NULL);
    }
}

void guessStart(guessSys* sys) {
    sys->running = 1;
    pthread_create(&sys->thread, NULL, guessWorker, sys);
}

void guessDraw(guessSys* sys) {
    for (size_t i = 0; i < sys->lastIndex; i++) {
        float x;
        float y;

        pthread_mutex_lock(&sys->mutexes[i]);
        x = sys->array[i].x; 
        y = sys->array[i].k * x + sys->array[i].b;
        pthread_mutex_unlock(&sys->mutexes[i]);

        float screenX = n.x0 + x;
        float screenY = n.y0 - y;

        if (screenX >= 0 && screenX <= n.SCREEN_WIDTH &&
            screenY >= 0 && screenY <= n.SCREEN_HEIGHT) {
            DrawCircle(screenX, screenY, n.guessCircleRadius, BLUE);
        }
    }
}

void guessStop(guessSys* sys) {
    sys->running = 0;
    pthread_cancel(sys->thread);

    free(sys->array);
    free(sys->mutexes);
}
