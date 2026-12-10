#pragma once

#include <stddef.h>

typedef enum {
    TK_EOF,          /* End of file */
    TK_ERR,          /* Error       */
    TK_ID,           /* Identifier  */

    /* Keywords */
    TK_KW_INT,       /* "int"       */
    TK_KW_RETURN,    /* "return"    */
    TK_KW_VOID,      /* "void"      */

    /* Literals */
    TK_LIT_INTEGER,  /* Integer     */

    /* Punctuation */
    TK_LBRACE,       /* "{"          */
    TK_RBRACE,       /* "}"          */
    TK_LPARENTHESIS, /* "("          */
    TK_RPARENTHESIS, /* ")"          */
    TK_SEMICOLON,    /* ";"          */

    /* Arithmetic */
    TK_PLUS,         /* "+"          */
    TK_MINUS,        /* "-"          */
    TK_STAR,         /* "*"          */
    TK_SLASH,        /* "/"          */
    TK_PERCENT,      /* "%"          */

    /* Count */
    TK_MAX,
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