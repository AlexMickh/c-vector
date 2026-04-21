#include "vector.h"

#include <string.h>

static int local_array[STACK_VECTOR_SIZE];

vector *vector_new()
{
    vector *vec = (vector *)malloc(sizeof(vector));
    vec->data = &local_array[0];
    vec->len = 0;
    vec->cap = STACK_VECTOR_SIZE;
    vec->is_on_stack = 1;

    return vec;
}

void vector_push(vector *vec, int data)
{
    if (vec->len == vec->cap)
    {
        if (vec->cap < 32)
            vec->cap *= 2;
        else
            vec->cap += 8;

        if (vec->is_on_stack == 1)
        {
            int *tmp = (int *)calloc(vec->cap, sizeof(int));
            memcpy(tmp, vec->data, STACK_VECTOR_SIZE);
            vec->data = tmp;
            vec->is_on_stack = 0;
        }
        else
            vec->data = (int *)realloc(vec->data, vec->cap * sizeof(int));
    }

    vec->data[vec->len++] = data;
}

optional vector_get(vector *vec, size_t index)
{
    optional result;
    if (index >= vec->len)
    {
        result.has_data = 0;
        return result;
    }

    result.data = vec->data[index];
    result.has_data = 1;

    return result;
}

void vector_resize(vector *vec, size_t size)
{
    if (size <= vec->cap)
        return;

    vec->cap = size;

    if (vec->is_on_stack == 1)
    {
        int *tmp = (int *)calloc(vec->cap, sizeof(int));
        memcpy(tmp, vec->data, STACK_VECTOR_SIZE);
        vec->data = tmp;
        vec->is_on_stack = 0;
    }
    else
        vec->data = (int *)realloc(vec->data, vec->cap * sizeof(int));
}

void vector_erase(vector *vec, size_t index)
{
    if (index >= vec->len)
        return;

    for (size_t i = index; i < vec->len - 1; i++)
    {
        vec->data[i] = vec->data[i + 1];
    }

    vec->len--;
}

void vector_free(vector *vec)
{
    if (vec->is_on_stack == 0)
        free(vec->data);

    free(vec);
}
