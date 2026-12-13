#include "arena.h"
#include <stdalign.h>
#include <stdlib.h>

#define ALIGN_UP(n, align) (((n) + ((align) - 1)) & ~((align) - 1))

int arena_init(Arena *a, size_t capacity) {
    size_t align = alignof(max_align_t);
    size_t aligned_cap = ALIGN_UP(capacity, align);

    a->buffer = aligned_alloc(align, aligned_cap);
    if (!a->buffer) {
        return -1;
    }

    a->capacity = aligned_cap;
    a->offset = 0;
    return 0;
}

void *arena_alloc(Arena *a, size_t size) {
    if (size == 0) {
        return NULL;
    }

    size_t align = alignof(max_align_t);
    size_t current = ALIGN_UP(a->offset, align);

    if (size > a->capacity || current > a->capacity - size) {
        return NULL;
    }

    void *ptr = a->buffer + current;
    a->offset = current + size;
    return ptr;
}

void arena_reset(Arena *a) {
    a->offset = 0;
}

void arena_destroy(Arena *a) {
    free(a->buffer);
    a->buffer = NULL;
    a->capacity = 0;
    a->offset = 0;
}
