#include <assert.h>
#include <frontend/ast.h>

/**************************************************
 * Helpers
 **************************************************/

static inline Node *ast_build_node(Arena *arena, NodeKind kind) {
    Node *node = arena_alloc(arena, sizeof(Node));
    *node      = (Node){.kind = kind};
    return node;
}

/**************************************************
 * Declarations
 **************************************************/

Node *ast_build_function_declaration_node(Arena *arena, Token name, Node *body) {
    assert(arena);
    assert(name.kind == TK_ID);
    assert(body);
    Node *node          = ast_build_node(arena, ND_FUNCTION);
    node->function.name = name;
    node->function.body = body;
    return node;
}

Node *ast_build_variable_declaration_node(Arena *arena, Token name, Node *initializer) {
    assert(arena);
    assert(name.kind == TK_ID);
    Node *node                 = ast_build_node(arena, ND_VARIABLE);
    node->variable.name        = name;
    node->variable.initializer = initializer;
    return node;
}

/**************************************************
 * Expressions
 **************************************************/

Node *ast_build_integer_expression_node(Arena *arena, long value) {
    assert(arena);
    Node *node          = ast_build_node(arena, ND_INTEGER);
    node->integer.value = value;
    return node;
}

Node *ast_build_unary_expression_node(Arena *arena, TokenKind operator, Node *operand) {
    assert(arena);
    assert(operator < TK_MAX);
    assert(operand);
    Node *node           = ast_build_node(arena, ND_UNARY);
    node->unary.operator = operator;
    node->unary.operand  = operand;
    return node;
}

Node *ast_build_binary_expression_node(Arena *arena, TokenKind operator, Node *left, Node *right) {
    assert(arena);
    assert(operator < TK_MAX);
    assert(left);
    assert(right);
    Node *node            = ast_build_node(arena, ND_BINARY);
    node->binary.operator = operator;
    node->binary.left     = left;
    node->binary.right    = right;
    return node;
}

Node *ast_build_id_expression_node(Arena *arena, Token name) {
    assert(arena);
    assert(name.kind == TK_ID);
    Node *node    = ast_build_node(arena, ND_ID);
    node->id.name = name;
    return node;
}

Node *ast_build_assignment_expression_node(Arena *arena, Node *left, Node *right) {
    assert(arena);
    assert(left);
    assert(left->kind == ND_ID);
    assert(right);
    Node *node         = ast_build_node(arena, ND_ASSIGN);
    node->assign.left  = left;
    node->assign.right = right;
    return node;
}
/**************************************************
 * Statements
 **************************************************/

void ast_append(Node *block, Node *node) {
    assert(block);
    assert(node);
    node->next = NULL;
    if (block->block.last) block->block.last->next = node;
    else block->block.first = node;
    block->block.last = node;
}

Node *ast_build_block_statement_node(Arena *arena) {
    assert(arena);
    return ast_build_node(arena, ND_BLOCK);
}

Node *ast_build_return_statement_node(Arena *arena, Node *value) {
    assert(arena);
    assert(value);
    Node *node      = ast_build_node(arena, ND_RETURN);
    node->ret.value = value;
    return node;
}

Node *ast_build_if_statement_node(Arena *arena, Node *condition, Node *then, Node *otherwise) {
    assert(arena);
    assert(condition);
    assert(then);
    Node *node                  = ast_build_node(arena, ND_IF);
    node->conditional.condition = condition;
    node->conditional.then      = then;
    node->conditional.otherwise = otherwise;
    return node;
}