#pragma once

#include <stddef.h>

typedef enum {
    /* Miscellaneous */
    TK_EOF,          /* End of file */
    TK_ERR,          /* Error       */
    TK_ID,           /* Identifier  */

    /* Keywords */
    TK_KW_INT,       /* "int"       */
    TK_KW_RETURN,    /* "return"    */
    TK_KW_VOID,      /* "void"      */
    TK_KW_IF,        /* "if"        */
    TK_KW_ELSE,      /* "else"      */

    /* Literals */
    TK_LIT_INTEGER,  /* Integer     */

    /* Punctuation */
    TK_LBRACE,       /* "{"          */
    TK_RBRACE,       /* "}"          */
    TK_LPARENTHESIS, /* "("          */
    TK_RPARENTHESIS, /* ")"          */
    TK_SEMICOLON,    /* ";"          */
    TK_ASSIGN,       /* "="          */

    /* Arithmetic */
    TK_PLUS,         /* "+"          */
    TK_MINUS,        /* "-"          */
    TK_STAR,         /* "*"          */
    TK_SLASH,        /* "/"          */
    TK_PERCENT,      /* "%"          */

    /* Unary */
    TK_TILDE,        /* "~"          */
    TK_BANG,         /* "!"          */

    /* Comparison */
    TK_EQUAL,        /* "=="         */
    TK_NOTEQUAL,     /* "!="         */
    TK_LESS,         /* "<"          */
    TK_LESSEQUAL,    /* "<="         */
    TK_GREATER,      /* ">"          */
    TK_GREATEREQUAL, /* ">="         */

    /* Count */
    TK_MAX,
} TokenKind;

/**
 * struct Token - Represents a token.
 * @kind: The token kind. One of TK_*.
 * @line: The token source line number. One-based.
 * @column: The token source column number. One-based.
 * @lexeme: The token text.
 * @length: The token text length.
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
 * @line: The current source line number. One-based.
 * @column: The current source column number. One-based.
 * @offset: The current source offset. Zero-based.
 */
typedef struct {
    size_t      line;
    size_t      column;
    const char *offset;
} Lexer;

/**
 * lexer_next() - Reads the next token starting at offset @lexer->offset.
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