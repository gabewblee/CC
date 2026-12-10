#pragma once

#include <stddef.h>

typedef struct ArenaBlock ArenaBlock;

/**
 * struct Arena - Represents a memory arena.
 * @head: The arena block list head.
 */
typedef struct {
    ArenaBlock *head;
} Arena;

/**
 * arena_alloc() - Allocates @size bytes from @arena.
 * @arena: The arena to allocate memory from.
 * @size: The allocation size.
 * Returns: The allocated memory.
 */
void *arena_alloc(Arena *arena, size_t size);

/**
 * arena_free() - Frees all allocated memory from @arena.
 * @arena: The arena to free memory from.
 */
void arena_free(Arena *arena);

/**
 * arena_init() - Initializes @arena.
 * @arena: The arena to initialize.
 */
void arena_init(Arena *arena);