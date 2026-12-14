#include <assert.h>
#include <error.h>
#include <frontend/ast.h>
#include <frontend/lexer.h>
#include <frontend/parser.h>
#include <stdbool.h>
#include <stdlib.h>

static void advance(Parser *parser);
static bool match(Parser *parser, TokenKind kind);
static Token expect(Parser *parser, TokenKind kind);
static Node *parse_function_declaration(Parser *parser);
static Node *parse_variable_declaration(Parser *parser);
static Node *parse_primary_expression(Parser *parser);
static Node *parse_unary_expression(Parser *parser);
static Node *parse_multiplicative_expression(Parser *parser);
static Node *parse_additive_expression(Parser *parser);
static Node *parse_relational_expression(Parser *parser);
static Node *parse_equality_expression(Parser *parser);
static Node *parse_assignment_expression(Parser *parser);
static Node *parse_expression(Parser *parser);
static Node *parse_block_statement(Parser *parser);
static Node *parse_return_statement(Parser *parser);
static Node *parse_if_statement(Parser *parser);
static Node *parse_expression_statement(Parser *parser);
static Node *parse_statement(Parser *parser);

/**************************************************
 * Helpers
 **************************************************/

static void advance(Parser *parser) {
    parser->lookahead = lexer_next(parser->lexer);
}

static bool match(Parser *parser, TokenKind kind) {
    if (parser->lookahead.kind != kind) return false;
    advance(parser);
    return true;
}

static Token expect(Parser *parser, TokenKind kind) {
    Token token = parser->lookahead;
    if (token.kind != kind) fatalf("%zu:%zu: error: expect(): expected token kind %d", token.line, token.column, (int)kind);
    advance(parser);
    return token;
}

/**************************************************
 * Declarations
 **************************************************/

static Node *parse_function_declaration(Parser *parser) {
    expect(parser, TK_KW_INT);
    Token name = expect(parser, TK_ID);
    expect(parser, TK_LPARENTHESIS);
    expect(parser, TK_KW_VOID);
    expect(parser, TK_RPARENTHESIS);
    Node *body = parse_block_statement(parser);
    return ast_build_function_declaration_node(parser->arena, name, body);
}

static Node *parse_variable_declaration(Parser *parser) {
    expect(parser, TK_KW_INT);
    Token name = expect(parser, TK_ID);
    Node *initializer = NULL;
    if (match(parser, TK_ASSIGN)) initializer = parse_expression(parser);
    expect(parser, TK_SEMICOLON);
    return ast_build_variable_declaration_node(parser->arena, name, initializer);
}

/**************************************************
 * Expressions
 **************************************************/

static Node *parse_primary_expression(Parser *parser) {
    if (match(parser, TK_LPARENTHESIS)) {
        Node *expression = parse_expression(parser);
        expect(parser, TK_RPARENTHESIS);
        return expression;
    }

    if (parser->lookahead.kind == TK_ID) {
        Token name = expect(parser, TK_ID);
        return ast_build_id_expression_node(parser->arena, name);
    }

    Token token = expect(parser, TK_LIT_INTEGER);
    return ast_build_integer_expression_node(parser->arena, strtol(token.lexeme, NULL, 10));
}

static Node *parse_unary_expression(Parser *parser) {
    if (parser->lookahead.kind == TK_PLUS || parser->lookahead.kind == TK_MINUS || parser->lookahead.kind == TK_TILDE || parser->lookahead.kind == TK_BANG) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *operand = parse_unary_expression(parser);
        return ast_build_unary_expression_node(parser->arena, operator.kind, operand);
    }

    return parse_primary_expression(parser);
}

static Node *parse_multiplicative_expression(Parser *parser) {
    Node *left = parse_unary_expression(parser);
    while (parser->lookahead.kind == TK_STAR || parser->lookahead.kind == TK_SLASH || parser->lookahead.kind == TK_PERCENT) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_unary_expression(parser);
        left = ast_build_binary_expression_node(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_additive_expression(Parser *parser) {
    Node *left = parse_multiplicative_expression(parser);
    while (parser->lookahead.kind == TK_PLUS || parser->lookahead.kind == TK_MINUS) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_multiplicative_expression(parser);
        left = ast_build_binary_expression_node(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_relational_expression(Parser *parser) {
    Node *left = parse_additive_expression(parser);
    while (parser->lookahead.kind == TK_LESS || parser->lookahead.kind == TK_LESSEQUAL || parser->lookahead.kind == TK_GREATER || parser->lookahead.kind == TK_GREATEREQUAL) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_additive_expression(parser);
        left = ast_build_binary_expression_node(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_equality_expression(Parser *parser) {
    /* == and != bind more loosely than <, <=, >, and >= */
    Node *left = parse_relational_expression(parser);
    while (parser->lookahead.kind == TK_EQUAL || parser->lookahead.kind == TK_NOTEQUAL) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_relational_expression(parser);
        left = ast_build_binary_expression_node(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_assignment_expression(Parser *parser) {
    /* a = b = c is parsed as a = (b = c) */
    Node *left = parse_equality_expression(parser);
    if (match(parser, TK_ASSIGN)) {
        Node *right = parse_assignment_expression(parser);
        return ast_build_assignment_expression_node(parser->arena, left, right);
    }
    
    return left;
}

static Node *parse_expression(Parser *parser) {
    return parse_assignment_expression(parser);
}

/**************************************************
 * Statements
 **************************************************/

static Node *parse_block_statement(Parser *parser) {
    expect(parser, TK_LBRACE);
    Node *block = ast_build_block_statement_node(parser->arena);
    while (parser->lookahead.kind != TK_RBRACE) {
        if (parser->lookahead.kind == TK_EOF) fatalf("%zu:%zu: error: parse_block_statement(): unexpected token kind EOF", parser->lookahead.line, parser->lookahead.column);
        if (parser->lookahead.kind == TK_KW_INT) ast_append(block, parse_variable_declaration(parser));
        else ast_append(block, parse_statement(parser));
    }

    expect(parser, TK_RBRACE);
    return block;
}

static Node *parse_return_statement(Parser *parser) {
    expect(parser, TK_KW_RETURN);
    Node *value = parse_expression(parser);
    expect(parser, TK_SEMICOLON);
    return ast_build_return_statement_node(parser->arena, value);
}

static Node *parse_if_statement(Parser *parser) {
    expect(parser, TK_KW_IF);
    expect(parser, TK_LPARENTHESIS);
    Node *condition = parse_expression(parser);
    expect(parser, TK_RPARENTHESIS);
    Node *then = parse_statement(parser);
    Node *otherwise = NULL;
    if (match(parser, TK_KW_ELSE)) otherwise = parse_statement(parser);
    return ast_build_if_statement_node(parser->arena, condition, then, otherwise);
}

static Node *parse_expression_statement(Parser *parser) {
    Node *expression = parse_expression(parser);
    expect(parser, TK_SEMICOLON);
    return expression;
}

static Node *parse_statement(Parser *parser) {
    switch (parser->lookahead.kind) {
        case TK_LBRACE:    return parse_block_statement(parser);
        case TK_KW_RETURN: return parse_return_statement(parser);
        case TK_KW_IF:     return parse_if_statement(parser);
        default:           return parse_expression_statement(parser);
    }
}

/**************************************************
 * Public
 **************************************************/

Node *parser_parse(Parser *parser) {
    assert(parser);
    Node *node = parse_function_declaration(parser);
    expect(parser, TK_EOF);
    return node;
}

void parser_init(Parser *parser, Arena *arena, Lexer *lexer) {
    assert(parser);
    assert(arena);
    assert(lexer);
    parser->arena     = arena;
    parser->lexer     = lexer;
    parser->lookahead = lexer_next(parser->lexer);
}