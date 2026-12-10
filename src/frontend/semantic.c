#include <assert.h>
#include <error.h>
#include <frontend/ast.h>
#include <frontend/semantic.h>
#include <frontend/type.h>
#include <limits.h>

static Type type_int  = {.kind = TYPE_INT};

static void analyze_function_declaration(Semantic *semantic, Node *node);
static Type *analyze_expression(Semantic *semantic, Node *node);
static void analyze_block_statement(Semantic *semantic, Node *node);
static void analyze_return_statement(Semantic *semantic, Node *node);
static void analyze_expression_statement(Semantic *semantic, Node *node);
static void analyze_statement(Semantic *semantic, Node *node);

/**************************************************
 * Declarations
 **************************************************/

static void analyze_function_declaration(Semantic *semantic, Node *node) {
    semantic->type = &type_int;
    analyze_statement(semantic, node->function.body);
    semantic->type = NULL;
}

/**************************************************
 * Expressions
 **************************************************/

static Type *analyze_integer_expression(Semantic *semantic, Node *node) {
    (void)semantic;
    if (node->integer.value > INT_MAX || node->integer.value < INT_MIN) fatalf("error: analyze_integer_expression(): %ld is out of range", (long)node->integer.value);
    node->type = &type_int;
    return node->type;
}

static Type *analyze_binary_expression(Semantic *semantic, Node *node) {
    Type *left = analyze_expression(semantic, node->binary.left), *right = analyze_expression(semantic, node->binary.right);
    if (left->kind != right->kind) fatalf("error: analyze_binary_expression(): %d and %d are incompatible types", (int)left->kind, (int)right->kind);
    node->type = left;
    return node->type;
}

static Type *analyze_expression(Semantic *semantic, Node *node) {
    (void)semantic;
    switch (node->kind) {
        case ND_INTEGER: return analyze_integer_expression(semantic, node);
        case ND_BINARY:  return analyze_binary_expression(semantic, node);
        default:         fatalf("error: analyze_expression(): unexpected expression node kind %d", (int)node->kind);
    }
}

/**************************************************
 * Statements
 **************************************************/

static void analyze_block_statement(Semantic *semantic, Node *node) {
    for (Node *statement = node->block.first; statement; statement = statement->next) analyze_statement(semantic, statement);
}

static void analyze_return_statement(Semantic *semantic, Node *node) {
    Type *type = analyze_expression(semantic, node->ret.value);
    if (type->kind != semantic->type->kind) fatalf("error: analyze_return_statement(): %d and %d are incompatible types", (int)type->kind, (int)semantic->type->kind);
}

static void analyze_expression_statement(Semantic *semantic, Node *node) {
    analyze_expression(semantic, node);
}

static void analyze_statement(Semantic *semantic, Node *node) {
    switch (node->kind) {
        /* Block, integer, and binary may be analyzed as statements */
        case ND_BLOCK:  analyze_block_statement(semantic, node);      break;
        case ND_INTEGER:
        case ND_BINARY: analyze_expression_statement(semantic, node); break;
        case ND_RETURN: analyze_return_statement(semantic, node);     break;
        default:        fatalf("error: analyze_statement(): unexpected statement node kind %d", (int)node->kind);
    }
}

/**************************************************
 * Public
 **************************************************/

void semantic_analyze(Semantic *semantic, Node *node) {
    assert(semantic);
    assert(node);
    if (node->kind != ND_FUNCTION) fatalf("error: semantic_analyze(): unexpected node kind %d", (int)node->kind);
    analyze_function_declaration(semantic, node);
}

void semantic_init(Semantic *semantic, Arena *arena) {
    assert(semantic);
    assert(arena);
    semantic->arena = arena;
    semantic->type  = NULL;
}