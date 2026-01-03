#ifndef GUESS_H
#define GUESS_H

#include <pthread.h>
#include "vector.h"

typedef struct {
    float k;
    float b;
    float x;
} guess;

typedef struct {
    guess* array;
    guess overall;
    
    pthread_mutex_t* mutexes;
    pthread_t thread;
    
    volatile size_t lastIndex;
    size_t size;
    int running;
    vector* points;
} guessSys;

void guessInit(guessSys* sys, size_t guesses, vector* vec);
void guessStart(guessSys* sys);
void guessDraw(guessSys* sys);
void guessStop(guessSys* sys);

#endif
