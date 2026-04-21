#ifndef VECTOR_H
#define VECTOR_H

#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    int *data;
    size_t len;
    size_t cap;
    uint8_t is_on_stack;
} vector;

typedef struct
{
    int data;
    uint8_t has_data;
} optional;

#define STACK_VECTOR_SIZE 10

vector *vector_new();

void vector_push(vector *vec, int data);

optional vector_get(vector *vec, size_t index);

void vector_resize(vector *vec, size_t size);

void vector_erase(vector *vec, size_t index);

void vector_free(vector *vec);

#endif
