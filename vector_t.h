#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdlib.h>

#define vec_push_back(vec, val) \
    __vec_push_back(vec, (void*)(val))
#define vec_at(type, vec, index) \
    (type)__vec_at((vec), (index))

typedef struct {
    void **values;
    size_t size;
    size_t capacity;
} vector_t;

vector_t *vec_create() {
    vector_t *vec = (vector_t*)malloc(sizeof(vector_t));
    vec->capacity = 8;
    vec->values = (void**)malloc(sizeof(void*) * vec->capacity);
    vec->size = 0;
    return vec;
}

void __vec_push_back(vector_t *vec, void *val) {
    if (vec->capacity <= vec->size) {
        vec->capacity *= 2;
        vec->values = (void**)realloc(vec->values, sizeof(val) * vec->capacity);
    }
    vec->values[vec->size++] = val;
}

void *__vec_at(vector_t *vec, ssize_t index) {
    if (index < 0 || index > vec->size - 1) {
        fprintf(stderr, "Index out of bounds of range (got %zd index, but size is %zu)\n", index, vec->size);
        exit(1);
    }
    return vec->values[index];
}