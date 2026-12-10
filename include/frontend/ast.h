#pragma once

#include <arena.h>
#include <frontend/lexer.h>
#include <frontend/type.h>

typedef enum {
    /* Declarations */
    ND_FUNCTION,

    /* Expressions */
    ND_INTEGER,
    ND_BINARY,

    /* Statements */
    ND_BLOCK,
    ND_RETURN,
    
    /* Count */
    ND_MAX,
} NodeKind;

typedef struct Node Node;

/**
 * struct Node - Represents an AST node.
 * @kind: The AST node kind.
 * @type: The AST node type.
 * @next: The next AST node.
 * @function: The function declaration AST node data.
 * @integer: The integer expression AST node data.
 * @binary: The binary expression AST node data.
 * @block: The block statement AST node data.
 * @ret: The return statement AST node data.
 */
struct Node {
    NodeKind kind;
    Type    *type;
    Node    *next;
    union {
        /* Declarations */
        struct {
            Token name;
            Node *body;
        } function;

        /* Expressions */
        struct {
            long value;
        } integer;

        struct {
            TokenKind operator;
            Node     *left;
            Node     *right;
        } binary;

        /* Statements */
        struct {
            Node *first;
            Node *last;
        } block;

        struct {
            Node *value;
        } ret;
    };
};

/**************************************************
 * Declarations
 **************************************************/

/**
 * ast_build_function_node() - Builds a function declaration AST node with @name and @body.
 * @arena: The arena to allocate memory from.
 * @name: The function name.
 * @body: The function body.
 * Returns: The function declaration AST node.
 */
Node *ast_build_function_node(Arena *arena, Token name, Node *body);

/**************************************************
 * Expressions
 **************************************************/

/**
 * ast_build_integer_node() - Builds an integer expression AST node with s@value.
 * @arena: The arena to allocate memory from.
 * @value: The integer value.
 * Returns: The integer expression AST node.
 */
Node *ast_build_integer_node(Arena *arena, long value);

/**
 * ast_build_binary_node() - Builds a binary expression AST node with @operator, @left, and @right.
 * @arena: The arena to allocate memory from.
 * @operator: The binary operator.
 * @left: The left operand.
 * @right: The right operand.
 * Returns: The binary expression AST node.
 */
Node *ast_build_binary_node(Arena *arena, TokenKind operator, Node *left, Node *right);

/**************************************************
 * Statements
 **************************************************/

/**
 * ast_append() - Appends @statement to the end of @block.
 * @block: The block statement AST node to append to.
 * @statement: The statement AST node to append.
 */
void ast_append(Node *block, Node *statement);

/**
 * ast_build_block_node() - Builds a block statement AST node.
 * @arena: The arena to allocate memory from.
 * Returns: The block statement AST node.
 */
Node *ast_build_block_node(Arena *arena);

/**
 * ast_build_return_node() - Builds a return statement AST node with @value.
 * @arena: The arena to allocate memory from.
 * @value: The return value.
 * Returns: The return statement AST node.
 */
Node *ast_build_return_node(Arena *arena, Node *value);