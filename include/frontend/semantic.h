#pragma once

#include <arena.h>
#include <frontend/type.h>

/**
 * struct Semantic - Represents a semantic analyzer.
 * @arena: The arena to allocate memory from.
 * @type: The function return type.
 */
typedef struct {
    Arena *arena;
    Type  *type;
} Semantic;

/**
 * semantic_analyze() - Semantically analyzes @node with @semantic.
 * @semantic: The semantic analyzer to analyze with.
 * @node: The AST node to analyze.
 */
void semantic_analyze(Semantic *semantic, ASTNode *node);

/**
 * semantic_init() - Initializes @semantic with @arena.
 * @semantic: The semantic analyzer to initialize.
 * @arena: The arena to initialize with.
 */
void semantic_init(Semantic *semantic, Arena *arena);