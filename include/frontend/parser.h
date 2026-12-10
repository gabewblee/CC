#pragma once

#include <arena.h>
#include <frontend/ast.h>
#include <frontend/lexer.h>

/**
 * struct Parser - Represents a parser.
 * @arena: The arena to allocate memory from.
 * @lexer: The lexer to tokenize with.
 * @lookahead: The lookahead token.
 */
typedef struct {
    Arena *arena;
    Lexer *lexer;
    Token  lookahead;
} Parser;

/**
 * parser_parse() - Parses the source code from @parser.
 * @parser: The parser to parse with.
 * Returns: The parsed AST node.
 */
ASTNode *parser_parse(Parser *parser);

/**
 * parser_init() - Initializes @parser with @arena and @lexer.
 * @parser: The parser to initialize.
 * @arena: The arena to initialize with.
 * @lexer: The lexer to initialize with.
 */
void parser_init(Parser *parser, Arena *arena, Lexer *lexer);