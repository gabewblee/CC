#pragma once

#include <arena.h>
#include <frontend/lexer.h>
#include <frontend/type.h>
#include <frontend/symbol.h>

typedef enum {
    /* Declarations */
    ND_FUNCTION,
    ND_VARIABLE,

    /* Expressions */
    ND_INTEGER,
    ND_UNARY,
    ND_BINARY,
    ND_ID,
    ND_ASSIGN,

    /* Statements */
    ND_BLOCK,
    ND_RETURN,
    ND_IF,
    
    /* Count */
    ND_MAX,
} NodeKind;

typedef struct Node Node;

/**
 * struct Node - Represents an AST node.
 * @type: The AST node type.
 * @kind: The AST node kind.
 * @next: The next AST node.
 * @function: The function declaration AST node data.
 * @integer: The integer expression AST node data.
 * @unary: The unary expression AST node data.
 * @binary: The binary expression AST node data.
 * @block: The block statement AST node data.
 * @ret: The return statement AST node data.
 * @conditional: The conditional statement AST node data.
 */
struct Node {
    Type    *type;
    NodeKind kind;
    Node    *next;
    union {
        /* Declarations */
        struct {
            Token name;
            Node *body;
        } function;

        struct {
            Token   name;
            Node   *initializer;
            Symbol *symbol;
        } variable;

        /* Expressions */
        struct {
            long value;
        } integer;

        struct {
            TokenKind operator;
            Node     *operand;
        } unary;

        struct {
            TokenKind operator;
            Node     *left;
            Node     *right;
        } binary;

        struct {
            Token   name;
            Symbol *symbol;
        } id;

        struct {
            Node *left;
            Node *right;
        } assign;

        /* Statements */
        struct {
            Node *first;
            Node *last;
        } block;

        struct {
            Node *value;
        } ret;

        struct {
            Node *condition;
            Node *then;
            Node *otherwise;
        } conditional;
    };
};

/**************************************************
 * Declarations
 **************************************************/

/**
 * ast_build_function_declaration_node() - Builds a function declaration AST node.
 * @arena: The arena to allocate memory from.
 * @name: The function name.
 * @body: The function body.
 * Returns: The function declaration AST node.
 */
Node *ast_build_function_declaration_node(Arena *arena, Token name, Node *body);

/**
 * ast_build_variable_declaration_node() - Builds a variable declaration AST node.
 * @arena: The arena to allocate memory from.
 * @name: The variable name.
 * @initializer: The variable initializer.
 * Returns: The variable declaration AST node.
 */
Node *ast_build_variable_declaration_node(Arena *arena, Token name, Node *initializer);

/**************************************************
 * Expressions
 **************************************************/

/**
 * ast_build_integer_expression_node() - Builds an integer expression AST node.
 * @arena: The arena to allocate memory from.
 * @value: The integer value.
 * Returns: The integer expression AST node.
 */
Node *ast_build_integer_expression_node(Arena *arena, long value);

/**
 * ast_build_unary_expression_node() - Builds a unary expression AST node.
 * @arena: The arena to allocate memory from.
 * @operator: The operator.
 * @operand: The operand.
 * Returns: The unary expression AST node.
 */
Node *ast_build_unary_expression_node(Arena *arena, TokenKind operator, Node *operand);

/**
 * ast_build_binary_expression_node() - Builds a binary expression AST node.
 * @arena: The arena to allocate memory from.
 * @operator: The binary operator.
 * @left: The left operand.
 * @right: The right operand.
 * Returns: The binary expression AST node.
 */
Node *ast_build_binary_expression_node(Arena *arena, TokenKind operator, Node *left, Node *right);

/**
 * ast_build_id_expression_node() - Builds an identifier expression AST node.
 * @arena: The arena to allocate memory from.
 * @name: The identifier name.
 * Returns: The identifier expression AST node.
 */
Node *ast_build_id_expression_node(Arena *arena, Token name);

/**
 * ast_build_assignment_expression_node() - Builds an assignment expression AST node.
 * @arena: The arena to allocate memory from.
 * @left: The left operand.
 * @right: The right operand.
 * Returns: The assignment expression AST node.
 */
Node *ast_build_assignment_expression_node(Arena *arena, Node *left, Node *right);

/**************************************************
 * Statements
 **************************************************/

/**
 * ast_append() - Appends @statement to @block.
 * @block: The block statement AST node to append to.
 * @statement: The statement AST node to append.
 */
void ast_append(Node *block, Node *statement);

/**
 * ast_build_block_statement_node() - Builds a block statement AST node.
 * @arena: The arena to allocate memory from.
 * Returns: The block statement AST node.
 */
Node *ast_build_block_statement_node(Arena *arena);

/**
 * ast_build_return_statement_node() - Builds a return statement AST node.
 * @arena: The arena to allocate memory from.
 * @value: The return value.
 * Returns: The return statement AST node.
 */
Node *ast_build_return_statement_node(Arena *arena, Node *value);

/**
 * ast_build_if_statement_node() - Builds an if statement AST node.
 * @arena: The arena to allocate memory from.
 * @condition: The condition.
 * @then: The then statement.
 * @otherwise: The otherwise statement.
 * Returns: The if statement AST node.
 */
Node *ast_build_if_statement_node(Arena *arena, Node *condition, Node *then, Node *otherwise);