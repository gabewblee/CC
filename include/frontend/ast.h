#pragma once

#include <arena.h>
#include <frontend/lexer.h>
#include <frontend/type.h>

typedef enum {
    AST_NODE_FUNCTION,
    AST_NODE_INTEGER,
    AST_NODE_RETURN,
} ASTNodeKind;

typedef struct ASTNode ASTNode;

/**
 * struct ASTNode - Represents an AST node.
 * @kind: The AST node kind.
 * @type: The AST node type.
 * @function: The function declaration AST node data.
 * @integer: The integer expression AST node data.
 * @ret: The return statement AST node data.
 */
struct ASTNode {
    ASTNodeKind kind;
    Type       *type;
    union {
        struct {
            Token    name;
            ASTNode *body;
        } function;
        struct {
            long value;
        } integer;
        struct {
            ASTNode *expression;
        } ret;
    };
};

/**
 * ast_build_function_declaration_node() - Builds a function declaration AST node with @name and @body.
 * @arena: The arena to allocate memory from.
 * @name: The function name.
 * @body: The function body.
 * Returns: The function declaration AST node.
 */
ASTNode *ast_build_function_declaration_node(Arena *arena, Token name, ASTNode *body);

/**
 * ast_build_integer_expression_node() - Builds an integer expression AST node with s@value.
 * @arena: The arena to allocate memory from.
 * @value: The integer value.
 * Returns: The integer expression AST node.
 */
ASTNode *ast_build_integer_expression_node(Arena *arena, long value);

/**
 * ast_build_return_statement_node() - Builds a return statement AST node with @expression.
 * @arena: The arena to allocate memory from.
 * @expression: The return expression.
 * Returns: The return statement AST node.
 */
ASTNode *ast_build_return_statement_node(Arena *arena, ASTNode *expression);