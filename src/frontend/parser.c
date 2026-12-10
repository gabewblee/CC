#include <error.h>
#include <frontend/ast.h>
#include <frontend/lexer.h>
#include <frontend/parser.h>
#include <stdbool.h>
#include <stdlib.h>

static ASTNode *parse_function_declaration(Parser *parser);
static ASTNode *parse_expression(Parser *parser);
static ASTNode *parse_statement(Parser *parser);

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

static ASTNode *parse_function_declaration(Parser *parser) {
    expect(parser, TOKEN_KEYWORD_INT);
    Token name = expect(parser, TOKEN_IDENTIFIER);
    expect(parser, TOKEN_LEFT_PARENTHESIS);
    expect(parser, TOKEN_KEYWORD_VOID);
    expect(parser, TOKEN_RIGHT_PARENTHESIS);
    expect(parser, TOKEN_LEFT_BRACE);
    ASTNode *body = parse_statement(parser);
    expect(parser, TOKEN_RIGHT_BRACE);
    return ast_build_function_declaration_node(parser->arena, name, body);
}

/**************************************************
 * Expressions
 **************************************************/

static ASTNode *parse_expression(Parser *parser) {
    Token token = expect(parser, TOKEN_LITERAL_INTEGER);
    long value = strtol(token.lexeme, NULL, 10);
    return ast_build_integer_expression_node(parser->arena, value);
}

/**************************************************
 * Statements
 **************************************************/

static ASTNode *parse_statement(Parser *parser) {
    expect(parser, TOKEN_KEYWORD_RETURN);
    ASTNode *expression = parse_expression(parser);
    expect(parser, TOKEN_SEMICOLON);
    return ast_build_return_statement_node(parser->arena, expression);
}

/**************************************************
 * Public
 **************************************************/

ASTNode *parser_parse(Parser *parser) {
    ASTNode *node = parse_function_declaration(parser);
    expect(parser, TOKEN_EOF);
    return node;
}

void parser_init(Parser *parser, Arena *arena, Lexer *lexer) {
    parser->arena     = arena;
    parser->lexer     = lexer;
    parser->lookahead = lexer_next(parser->lexer);
}