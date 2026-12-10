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
    ND_RETURN,
    
    ND_MAX,
} NodeKind;

typedef struct Node Node;

/**
 * struct Node - Represents an AST node.
 * @kind: The AST node kind.
 * @type: The AST node type.
 * @function: The function declaration AST node data.
 * @integer: The integer expression AST node data.
 * @binary: The binary expression AST node data.
 * @ret: The return statement AST node data.
 */
struct Node {
    NodeKind kind;
    Type    *type;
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
            Node *value;
        } ret;
    };
};

/**************************************************
 * Declarations
 **************************************************/

/**
 * ast_function() - Builds a function declaration AST node with @name and @body.
 * @arena: The arena to allocate memory from.
 * @name: The function name.
 * @body: The function body.
 * Returns: The function declaration AST node.
 */
Node *ast_function(Arena *arena, Token name, Node *body);

/**************************************************
 * Expressions
 **************************************************/

/**
 * ast_integer() - Builds an integer expression AST node with s@value.
 * @arena: The arena to allocate memory from.
 * @value: The integer value.
 * Returns: The integer expression AST node.
 */
Node *ast_integer(Arena *arena, long value);

/**
 * ast_binary() - Builds a binary expression AST node with @operator, @left, and @right.
 * @arena: The arena to allocate memory from.
 * @operator: The binary operator.
 * @left: The left operand.
 * @right: The right operand.
 * Returns: The binary expression AST node.
 */
Node *ast_binary(Arena *arena, TokenKind operator, Node *left, Node *right);

/**************************************************
 * Statements
 **************************************************/

/**
 * ast_return() - Builds a return statement AST node with @value.
 * @arena: The arena to allocate memory from.
 * @value: The return value.
 * Returns: The return statement AST node.
 */
Node *ast_return(Arena *arena, Node *value);