#include <error.h>
#include <frontend/ast.h>
#include <frontend/lexer.h>
#include <frontend/parser.h>
#include <stdbool.h>
#include <stdlib.h>

static Node *parse_function(Parser *parser);
static Node *parse_primary(Parser *parser);
static Node *parse_multiplicative(Parser *parser);
static Node *parse_additive(Parser *parser);
static Node *parse_expression(Parser *parser);
static Node *parse_statement(Parser *parser);

/**************************************************
 * Helpers
 **************************************************/

static void advance(Parser *parser) {
    parser->lookahead = lexer_next(parser->lexer);
}

static bool match(Parser *parser, TokenKind kind) {
    if (parser->lookahead.kind == kind) {
        advance(parser);
        return true;
    }

    return false;
}

static Token expect(Parser *parser, TokenKind kind) {
    Token token = parser->lookahead;
    if (token.kind != kind) fatalf("%zu:%zu: error: expect(): expected token kind %d, got %d", token.line, token.column, (int)kind, (int)token.kind);
    advance(parser);
    return token;
}

/**************************************************
 * Declarations
 **************************************************/

static Node *parse_function(Parser *parser) {
    expect(parser, TK_KW_INT);
    Token name = expect(parser, TK_ID);
    expect(parser, TK_LPARENTHESIS);
    expect(parser, TK_KW_VOID);
    expect(parser, TK_RPARENTHESIS);
    expect(parser, TK_LBRACE);
    Node *body = parse_statement(parser);
    expect(parser, TK_RBRACE);
    return ast_function(parser->arena, name, body);
}

/**************************************************
 * Expressions
 **************************************************/

static Node *parse_primary(Parser *parser) {
    if (match(parser, TK_LPARENTHESIS)) {
        Node *expression = parse_expression(parser);
        expect(parser, TK_RPARENTHESIS);
        return expression;
    }

    Token token = expect(parser, TK_LIT_INTEGER);
    return ast_integer(parser->arena, strtol(token.lexeme, NULL, 10));
}

static Node *parse_multiplicative(Parser *parser) {
    Node *left = parse_primary(parser);
    while (parser->lookahead.kind == TK_STAR || parser->lookahead.kind == TK_SLASH || parser->lookahead.kind == TK_PERCENT) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_primary(parser);
        left = ast_binary(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_additive(Parser *parser) {
    Node *left = parse_multiplicative(parser);
    while (parser->lookahead.kind == TK_PLUS || parser->lookahead.kind == TK_MINUS) {
        Token operator = parser->lookahead;
        advance(parser);
        Node *right = parse_multiplicative(parser);
        left = ast_binary(parser->arena, operator.kind, left, right);
    }

    return left;
}

static Node *parse_expression(Parser *parser) {
    return parse_additive(parser);
}

/**************************************************
 * Statements
 **************************************************/

static Node *parse_statement(Parser *parser) {
    expect(parser, TK_KW_RETURN);
    Node *expression = parse_expression(parser);
    expect(parser, TK_SEMICOLON);
    return ast_return(parser->arena, expression);
}

/**************************************************
 * Public
 **************************************************/

Node *parser_parse(Parser *parser) {
    Node *node = parse_function(parser);
    expect(parser, TK_EOF);
    return node;
}

void parser_init(Parser *parser, Arena *arena, Lexer *lexer) {
    parser->arena     = arena;
    parser->lexer     = lexer;
    parser->lookahead = lexer_next(parser->lexer);
}