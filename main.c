#include <stdio.h>
#include "vector.h"

int main()
{
    vector *vec = vector_new();

    vector_push(vec, 5);
    vector_push(vec, 6);
    vector_push(vec, 7);
    vector_push(vec, 8);
    vector_push(vec, 9);
    vector_push(vec, 10);

    vector_erase(vec, 0);
    
    optional result = {.has_data = 1};

    for (size_t i = 0; result.has_data > 0; i++)
    {
        result = vector_get(vec, i);
        if (result.has_data != 0)
        {
            printf("%d\n", result.data);
        }
    }
    printf("cap: %zu\n", vec->cap);

    vector_free(vec);
    
    return 0;
}
