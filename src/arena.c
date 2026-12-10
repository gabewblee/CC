#include <arena.h>
#include <assert.h>
#include <error.h>
#include <stdint.h>
#include <stdlib.h>

#define ARENA_BLOCK_SIZE 4096

struct ArenaBlock {
    ArenaBlock                         *next;
    size_t                              capacity;
    size_t                              used;
    _Alignas(max_align_t) unsigned char memory[];
};

void *arena_alloc(Arena *arena, size_t size) {
    assert(arena);
    assert(size > 0);
    size_t alignment = _Alignof(max_align_t);
    if (size > SIZE_MAX - alignment + 1) {
        errorf("error: arena_alloc(): %zu is too large", size);
        return NULL;
    }

    size = (size + alignment - 1) & ~(alignment - 1);
    ArenaBlock *block = arena->head;
    if (!block || size > block->capacity - block->used) {
        size_t capacity = size > ARENA_BLOCK_SIZE ? size : ARENA_BLOCK_SIZE;
        block           = (ArenaBlock *)malloc(sizeof(ArenaBlock) + capacity);
        block->next     = arena->head;
        block->capacity = capacity;
        block->used     = 0;
        arena->head     = block;
    }

    void *ptr = block->memory + block->used;
    block->used += size;
    return ptr;
}

void arena_free(Arena *arena) {
    assert(arena);
    ArenaBlock *block = arena->head;
    while (block) {
        ArenaBlock *next = block->next;
        free(block);
        block = next;
    }

    arena->head = NULL;
}

void arena_init(Arena *arena) {
    assert(arena);
    arena->head = NULL;
}