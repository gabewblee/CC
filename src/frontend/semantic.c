#include <assert.h>
#include <error.h>
#include <frontend/ast.h>
#include <frontend/semantic.h>
#include <frontend/type.h>
#include <limits.h>
#include <stdbool.h>

static Type type_int  = {.kind = TYPE_INT};

static bool is_modifiable_lvalue(Node *node);
static void analyze_function_declaration(Semantic *semantic, Node *node);
static void analyze_variable_declaration(Semantic *semantic, Node *node);
static Type *analyze_integer_expression(Semantic *semantic, Node *node);
static Type *analyze_unary_expression(Semantic *semantic, Node *node);
static Type *analyze_binary_expression(Semantic *semantic, Node *node);
static Type *analyze_id_expression(Semantic *semantic, Node *node);
static Type *analyze_assignment_expression(Semantic *semantic, Node *node);
static Type *analyze_expression(Semantic *semantic, Node *node);
static void analyze_block_statement(Semantic *semantic, Node *node);
static void analyze_return_statement(Semantic *semantic, Node *node);
static void analyze_if_statement(Semantic *semantic, Node *node);
static void analyze_expression_statement(Semantic *semantic, Node *node);
static void analyze_statement(Semantic *semantic, Node *node);

/**************************************************
 * Helpers
 **************************************************/

static bool is_modifiable_lvalue(Node *node) {
    return node->kind == ND_ID;
}

/**************************************************
 * Declarations
 **************************************************/

static void analyze_function_declaration(Semantic *semantic, Node *node) {
    assert(node->kind == ND_FUNCTION);
    semantic->function.type = &type_int;
    analyze_statement(semantic, node->function.body);
    semantic->function.type = NULL;
}

static void analyze_variable_declaration(Semantic *semantic, Node *node) {
    assert(node->kind == ND_VARIABLE);
    node->type = &type_int;
    Symbol *symbol = symbol_table_put(&semantic->symbols, node->type, node->variable.name);
    if (!symbol) fatalf("error: analyze_variable_declaration(): %.*s redeclared", (int)node->variable.name.length, node->variable.name.lexeme);
    node->variable.symbol = symbol;
    if (node->variable.initializer) {
        Type *type = analyze_expression(semantic, node->variable.initializer);
        if (type->kind != node->type->kind) fatalf("error: analyze_variable_declaration(): %d and %d are incompatible types", (int)type->kind, (int)node->type->kind);
    }
}

/**************************************************
 * Expressions
 **************************************************/

static Type *analyze_integer_expression(Semantic *semantic, Node *node) {
    (void)semantic;
    assert(node->kind == ND_INTEGER);
    if (node->integer.value > INT_MAX || node->integer.value < INT_MIN) fatalf("error: analyze_integer_expression(): %ld is out of range", (long)node->integer.value);
    node->type = &type_int;
    return node->type;
}

static Type *analyze_unary_expression(Semantic *semantic, Node *node) {
    assert(node->kind == ND_UNARY);
    node->type = analyze_expression(semantic, node->unary.operand);
    return node->type;
}

static Type *analyze_binary_expression(Semantic *semantic, Node *node) {
    assert(node->kind == ND_BINARY);
    Type *left = analyze_expression(semantic, node->binary.left), *right = analyze_expression(semantic, node->binary.right);
    if (left->kind != right->kind) fatalf("error: analyze_binary_expression(): %d and %d are incompatible types", (int)left->kind, (int)right->kind);
    node->type = left;
    return node->type;
}

static Type *analyze_id_expression(Semantic *semantic, Node *node) {
    (void)semantic;
    assert(node->kind == ND_ID);
    Symbol *symbol = symbol_table_get(&semantic->symbols, node->id.name);
    if (!symbol) fatalf("error: analyze_id_expression(): %.*s undeclared", (int)node->id.name.length, node->id.name.lexeme);
    node->type      = symbol->type;
    node->id.symbol = symbol;
    return node->type;
}

static Type *analyze_assignment_expression(Semantic *semantic, Node *node) {
    assert(node->kind == ND_ASSIGN);
    Node *left = node->assign.left, *right = node->assign.right;
    if (!is_modifiable_lvalue(left)) fatalf("error: analyze_assignment_expression(): %.*s is not a modifiable lvalue", (int)left->id.name.length, left->id.name.lexeme);
    Type *ltype = analyze_expression(semantic, left), *rtype = analyze_expression(semantic, right);
    if (ltype->kind != rtype->kind) fatalf("error: analyze_assignment_expression(): %d and %d are incompatible types", (int)ltype->kind, (int)rtype->kind);
    node->type = ltype;
    return node->type;
}

static Type *analyze_expression(Semantic *semantic, Node *node) {
    (void)semantic;
    switch (node->kind) {
        case ND_INTEGER: return analyze_integer_expression(semantic, node);
        case ND_UNARY:   return analyze_unary_expression(semantic, node);
        case ND_BINARY:  return analyze_binary_expression(semantic, node);
        case ND_ID:      return analyze_id_expression(semantic, node);
        case ND_ASSIGN:  return analyze_assignment_expression(semantic, node);
        default:         fatalf("error: analyze_expression(): unexpected expression node kind %d", (int)node->kind);
    }
}

/**************************************************
 * Statements
 **************************************************/

static void analyze_block_statement(Semantic *semantic, Node *node) {
    assert(node->kind == ND_BLOCK);
    symbol_table_enter_scope(&semantic->symbols);
    for (Node *statement = node->block.first; statement; statement = statement->next) {
        switch (statement->kind) {
            case ND_VARIABLE: analyze_variable_declaration(semantic, statement); break;
            default:          analyze_statement(semantic, statement);            break;
        }
    }

    symbol_table_exit_scope(&semantic->symbols);
}

static void analyze_return_statement(Semantic *semantic, Node *node) {
    assert(node->kind == ND_RETURN);
    Type *type = analyze_expression(semantic, node->ret.value);
    if (type->kind != semantic->function.type->kind) fatalf("error: analyze_return_statement(): %d and %d are incompatible types", (int)type->kind, (int)semantic->function.type->kind);
}

static void analyze_if_statement(Semantic *semantic, Node *node) {
    assert(node->kind == ND_IF);
    Type *condition = analyze_expression(semantic, node->conditional.condition);
    if (condition->kind != TYPE_INT) fatalf("error: analyze_if_statement(): if condition must be scalar type");
    analyze_statement(semantic, node->conditional.then);
    if (node->conditional.otherwise) analyze_statement(semantic, node->conditional.otherwise);
}

static void analyze_expression_statement(Semantic *semantic, Node *node) {
    analyze_expression(semantic, node);
}

static void analyze_statement(Semantic *semantic, Node *node) {
    switch (node->kind) {
        case ND_BLOCK:  analyze_block_statement(semantic, node);      break;
        case ND_RETURN: analyze_return_statement(semantic, node);     break;
        case ND_IF:     analyze_if_statement(semantic, node);         break;
        /* Expression statements */
        case ND_INTEGER:
        case ND_UNARY:
        case ND_BINARY:
        case ND_ID:
        case ND_ASSIGN: analyze_expression_statement(semantic, node); break;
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
    semantic->function.type = NULL;
    symbol_table_init(&semantic->symbols, arena);
}