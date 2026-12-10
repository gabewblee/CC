#include <assert.h>
#include <frontend/ast.h>

/**************************************************
 * Helpers
 **************************************************/

static ASTNode *ast_build_node(Arena *arena, ASTNodeKind kind) {
    ASTNode *node = (ASTNode *)arena_alloc(arena, sizeof(ASTNode));
    node->kind    = kind;
    return node;
}

/**************************************************
 * Declarations
 **************************************************/

ASTNode *ast_build_function_declaration_node(Arena *arena, Token name, ASTNode *body) {
    ASTNode *node       = ast_build_node(arena, AST_NODE_FUNCTION);
    node->function.name = name;
    node->function.body = body;
    return node;
}

/**************************************************
 * Expressions
 **************************************************/

ASTNode *ast_build_integer_expression_node(Arena *arena, long value) {
    ASTNode *node       = ast_build_node(arena, AST_NODE_INTEGER);
    node->kind          = AST_NODE_INTEGER;
    node->integer.value = value;
    return node;
}

/**************************************************
 * Statements
 **************************************************/

ASTNode *ast_build_return_statement_node(Arena *arena, ASTNode *expression) {
    ASTNode *node        = ast_build_node(arena, AST_NODE_RETURN);
    node->ret.expression = expression;
    return node;
}