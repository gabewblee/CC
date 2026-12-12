#pragma once

#include <arena.h>
#include <frontend/symbol.h>
#include <frontend/type.h>

/**
 * struct FunctionContext - Represents a function context.
 * @type: The function return type.
 */
typedef struct {
    Type *type;
} FunctionContext;

/**
 * struct Semantic - Represents a semantic analyzer.
 * @function: The current function context.
 * @symbols: The current symbol table.
 */
typedef struct {
    FunctionContext function;
    SymbolTable     symbols;
} Semantic;

/**
 * semantic_analyze() - Semantically analyzes @node with @semantic.
 * @semantic: The semantic analyzer to analyze with.
 * @node: The AST node to analyze.
 */
void semantic_analyze(Semantic *semantic, Node *node);

/**
 * semantic_init() - Initializes @semantic with @arena.
 * @semantic: The semantic analyzer to initialize.
 * @arena: The arena to initialize with.
 */
void semantic_init(Semantic *semantic, Arena *arena);