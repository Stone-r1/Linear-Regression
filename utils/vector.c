#include "vector.h"
#include <stdlib.h>
#include <string.h>

void vinit(vector* vec, size_t elementSize) {
    vec->size = 0;
    vec->capacity = 2;
    vec->elementSize = elementSize;
    vec->data = malloc(vec->capacity * elementSize); 
}

void push_back(vector* vec, void* element) {
    if (vec->size >= vec->capacity) {
        vec->capacity *= 2;
        vec->data = realloc(vec->data, vec->capacity * vec->elementSize);
    }

    memcpy((char*)vec->data + vec->size * vec->elementSize, element, vec->elementSize);
    vec->size++;
}

void* vget(vector* vec, size_t index) {
    if (index > vec->size) {
        return NULL;
    }

    return (char*)vec->data + index * vec->elementSize;
}

void vfree(vector* vec) {
    free(vec->data);
    vec->data = 0;
    vec->size = 0;
    vec->capacity = 0;
    vec->elementSize = 0;
}

void reserve(vector* vec, size_t capacity) {
    vec->capacity = capacity;
    vec->data = realloc(vec->data, capacity * vec->elementSize);
}
