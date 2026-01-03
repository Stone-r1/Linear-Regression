#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct {
    void* data;
    size_t size;
    size_t capacity;
    size_t elementSize;
} vector;

void vinit(vector* vec, size_t elementSize);
void push_back(vector* vec, void* element);
void* vget(vector* vec, size_t index);
void vfree(vector* vec);
void reserve(vector* vec, size_t capacity);

#endif
