#include <assert.h>
#include <frontend/ast.h>

/**************************************************
 * Helpers
 **************************************************/

static Node *ast_node(Arena *arena, NodeKind kind) {
    Node *node = (Node *)arena_alloc(arena, sizeof(Node));
    node->kind = kind;
    return node;
}

/**************************************************
 * Declarations
 **************************************************/

Node *ast_function(Arena *arena, Token name, Node *body) {
    Node *node          = ast_node(arena, ND_FUNCTION);
    node->function.name = name;
    node->function.body = body;
    return node;
}

/**************************************************
 * Expressions
 **************************************************/

Node *ast_integer(Arena *arena, long value) {
    Node *node          = ast_node(arena, ND_INTEGER);
    node->kind          = ND_INTEGER;
    node->integer.value = value;
    return node;
}

Node *ast_binary(Arena *arena, TokenKind operator, Node *left, Node *right) {
    Node *node            = ast_node(arena, ND_BINARY);
    node->binary.operator = operator;
    node->binary.left     = left;
    node->binary.right    = right;
    return node;
}

/**************************************************
 * Statements
 **************************************************/

Node *ast_return(Arena *arena, Node *value) {
    Node *node           = ast_node(arena, ND_RETURN);
    node->ret.value = value;
    return node;
}