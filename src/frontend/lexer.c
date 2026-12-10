#include <ctype.h>
#include <frontend/lexer.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    TokenKind   kind;
    const char *lexeme;
} Keywords;

static const Keywords keywords[] = {
    {TOKEN_KEYWORD_INT,    "int"   },
    {TOKEN_KEYWORD_RETURN, "return"},
    {TOKEN_KEYWORD_VOID,   "void"  },
};

static inline Token tokenize(TokenKind kind, size_t line, size_t column, const char *lexeme, size_t length) {
    return (Token){
        .kind   = kind,
        .line   = line,
        .column = column,
        .lexeme = lexeme,
        .length = length,
    };
}

static char advance(Lexer *lexer) {
    char c = *lexer->offset;
    if (c == '\0') return c;

    lexer->offset++;
    if (c == '\n') {
        lexer->line++;
        lexer->column = 1;
    } else {
        lexer->column++;
    }

    return c;
}

static bool same(const char *s1, const char *s2, size_t length) {
    /* length == strlen(s2) */
    if (strlen(s1) == length && memcmp(s1, s2, length) == 0) return true;
    return false;
}

static inline void handle_blank(Lexer *lexer) {
    while (isspace((unsigned char)*lexer->offset)) advance(lexer);
}

static inline Token handle_digits(Lexer *lexer) {
    Token token = tokenize(TOKEN_LITERAL_INTEGER, lexer->line, lexer->column, lexer->offset, 0);
    while (isdigit((unsigned char)*lexer->offset)) advance(lexer);
    token.length = lexer->offset - token.lexeme;
    return token;
}

static inline Token handle_identifier(Lexer *lexer) {
    Token token = tokenize(TOKEN_IDENTIFIER, lexer->line, lexer->column, lexer->offset, 0);
    while (isalnum((unsigned char)*lexer->offset) || *lexer->offset == '_') advance(lexer);
    token.length = lexer->offset - token.lexeme;

    size_t n = sizeof(keywords) / sizeof(keywords[0]);
    for (size_t i = 0; i < n; i++) {
        if (same(keywords[i].lexeme, token.lexeme, token.length)) {
            token.kind = keywords[i].kind;
            break;
        }
    }

    return token;
}

Token lexer_next(Lexer *lexer) {
    handle_blank(lexer);
    const char c = *lexer->offset;
    if (c == '\0')                             return tokenize(TOKEN_EOF, lexer->line, lexer->column, lexer->offset, 1);
    if (isdigit((unsigned char)c))             return handle_digits(lexer);
    if (isalpha((unsigned char)c) || c == '_') return handle_identifier(lexer);

    TokenKind kind;
    switch (c) {
        case '{': kind = TOKEN_LEFT_BRACE;        break;
        case '}': kind = TOKEN_RIGHT_BRACE;       break;
        case '(': kind = TOKEN_LEFT_PARENTHESIS;  break;
        case ')': kind = TOKEN_RIGHT_PARENTHESIS; break;
        case ';': kind = TOKEN_SEMICOLON;         break;
        case '+': kind = TOKEN_PLUS;              break;
        case '-': kind = TOKEN_MINUS;             break;
        case '*': kind = TOKEN_STAR;              break;
        case '/': kind = TOKEN_SLASH;             break;
        default:  kind = TOKEN_ERROR;             break;
    }

    Token token = tokenize(kind, lexer->line, lexer->column, lexer->offset, 1);
    advance(lexer);
    return token;
}

void lexer_init(Lexer *lexer, const char *source) {
    lexer->line   = 1;
    lexer->column = 1;
    lexer->offset = source;
}