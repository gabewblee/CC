#include <error.h>
#include <frontend/ast.h>
#include <frontend/semantic.h>
#include <frontend/type.h>
#include <limits.h>

static Type type_int  = {.kind = TYPE_INT};

static void analyze_function_declaration(Semantic *semantic, ASTNode *node);
static Type *analyze_expression(Semantic *semantic, ASTNode *node);
static void analyze_statement(Semantic *semantic, ASTNode *node);

/**************************************************
 * Declarations
 **************************************************/

static void analyze_function_declaration(Semantic *semantic, ASTNode *node) {
    semantic->type = &type_int;
    analyze_statement(semantic, node->function.body);
    semantic->type = NULL;
}

/**************************************************
 * Expressions
 **************************************************/

static Type *analyze_expression(Semantic *semantic, ASTNode *node) {
    (void)semantic;
    switch (node->kind) {
        case AST_NODE_INTEGER:
            if (node->integer.value > INT_MAX || node->integer.value < INT_MIN) fatalf("error: analyze_expression(): integer is out of range");
            node->type = &type_int;
            return node->type;
        default:
            fatalf("error: analyze_expression(): invalid expression node");
    }
}

/**************************************************
 * Statements
 **************************************************/

static void analyze_statement(Semantic *semantic, ASTNode *node) {
    switch (node->kind) {
        case AST_NODE_RETURN: {
            Type *type = analyze_expression(semantic, node->ret.expression);
            if (type->kind != semantic->type->kind) fatalf("error: analyze_statement(): incompatible return type");
            break;
        }
        default:
            fatalf("error: analyze_statement(): invalid statement node");
    }
}

/**************************************************
 * Public
 **************************************************/

void semantic_analyze(Semantic *semantic, ASTNode *node) {
    if (node->kind != AST_NODE_FUNCTION) fatalf("error: semantic_analyze(): expected function node");
    analyze_function_declaration(semantic, node);
}

void semantic_init(Semantic *semantic, Arena *arena) {
    semantic->arena = arena;
    semantic->type  = NULL;
}