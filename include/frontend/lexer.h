#pragma once

#include <stddef.h>

typedef enum {
    TOKEN_EOF,               /* End of file */
    TOKEN_ERROR,             /* Error       */
    TOKEN_IDENTIFIER,        /* Identifier  */

    /* Keywords */
    TOKEN_KEYWORD_INT,       /* "int"       */
    TOKEN_KEYWORD_RETURN,    /* "return"    */
    TOKEN_KEYWORD_VOID,      /* "void"      */

    /* Literals */
    TOKEN_LITERAL_INTEGER,   /* Integer     */

    /* Punctuation */
    TOKEN_LEFT_BRACE,        /* "{"          */
    TOKEN_RIGHT_BRACE,       /* "}"          */
    TOKEN_LEFT_PARENTHESIS,  /* "("          */
    TOKEN_RIGHT_PARENTHESIS, /* ")"          */
    TOKEN_SEMICOLON,         /* ";"          */

    /* Arithmetic */
    TOKEN_PLUS,              /* "+"          */
    TOKEN_MINUS,             /* "-"          */
    TOKEN_STAR,              /* "*"          */
    TOKEN_SLASH,             /* "/"          */
} TokenKind;

/**
 * struct Token - Represents a source token.
 * @kind: The token kind.
 * @line: The token source line number.
 * @column: The token source column number.
 * @lexeme: The token lexeme.
 * @length: The token lexeme length.
 */
typedef struct {
    TokenKind   kind;
    size_t      line;
    size_t      column;
    const char *lexeme;
    size_t      length;
} Token;

/**
 * struct Lexer - Represents a lexer.
 * @line: The current source line number.
 * @column: The current source column number.
 * @offset: The current source offset.
 */
typedef struct {
    size_t      line;
    size_t      column;
    const char *offset;
} Lexer;

/**
 * lexer_next() - Reads the next token from @lexer.
 * @lexer: The lexer to read from.
 * Returns: The next token from @lexer.
 */
Token lexer_next(Lexer *lexer);

/**
 * lexer_init() - Initializes @lexer with @source.
 * @lexer: The lexer to initialize.
 * @source: The source code to initialize with.
 */
void lexer_init(Lexer *lexer, const char *source);