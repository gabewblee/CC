#include <assert.h>
#include <ctype.h>
#include <frontend/lexer.h>
#include <stdbool.h>
#include <string.h>

struct {
    TokenKind   kind;
    const char *lexeme;
} keywords[] = {
    {TK_KW_INT,    "int"   },
    {TK_KW_RETURN, "return"},
    {TK_KW_VOID,   "void"  },
    {TK_KW_IF,     "if"    },
    {TK_KW_ELSE,   "else"  },
};

/**************************************************
 * Helpers
 **************************************************/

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

static inline bool same(const char *s1, const char *s2, size_t length) {
    /* length == strlen(s2) */
    if (strlen(s1) == length && memcmp(s1, s2, length) == 0) return true;
    return false;
}

static inline void handle_blank(Lexer *lexer) {
    /* Ignores ' ', '\t', '\n', '\r', '\f', and '\v' */
    while (isspace((unsigned char)*lexer->offset)) advance(lexer);
}

static inline Token handle_digits(Lexer *lexer) {
    Token token = tokenize(TK_LIT_INTEGER, lexer->line, lexer->column, lexer->offset, 0);
    while (isdigit((unsigned char)*lexer->offset)) advance(lexer);
    token.length = lexer->offset - token.lexeme;
    return token;
}

static inline Token handle_id(Lexer *lexer) {
    Token token = tokenize(TK_ID, lexer->line, lexer->column, lexer->offset, 0);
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

static inline Token handle_operator(Lexer *lexer, char next, TokenKind matched, TokenKind unmatched) {
    Token token = tokenize(unmatched, lexer->line, lexer->column, lexer->offset, 1);
    advance(lexer);
    if (*lexer->offset == next) {
        advance(lexer);
        token.kind   = matched;
        token.length = 2;
    }

    return token;
}

/**************************************************
 * Public
 **************************************************/

Token lexer_next(Lexer *lexer) {
    assert(lexer);
    handle_blank(lexer);
    const char c = *lexer->offset;
    if (c == '\0')                             return tokenize(TK_EOF, lexer->line, lexer->column, lexer->offset, 1);
    if (isdigit((unsigned char)c))             return handle_digits(lexer);
    if (isalpha((unsigned char)c) || c == '_') return handle_id(lexer);
    if (c == '=')                              return handle_operator(lexer, '=', TK_EQUAL, TK_ASSIGN);
    if (c == '!')                              return handle_operator(lexer, '=', TK_NOTEQUAL, TK_BANG);
    if (c == '<')                              return handle_operator(lexer, '=', TK_LESSEQUAL, TK_LESS);
    if (c == '>')                              return handle_operator(lexer, '=', TK_GREATEREQUAL, TK_GREATER);

    TokenKind kind;
    switch (c) {
        case '{': kind = TK_LBRACE;       break;
        case '}': kind = TK_RBRACE;       break;
        case '(': kind = TK_LPARENTHESIS; break;
        case ')': kind = TK_RPARENTHESIS; break;
        case ';': kind = TK_SEMICOLON;    break;
        case '+': kind = TK_PLUS;         break;
        case '-': kind = TK_MINUS;        break;
        case '*': kind = TK_STAR;         break;
        case '/': kind = TK_SLASH;        break;
        case '%': kind = TK_PERCENT;      break;
        case '~': kind = TK_TILDE;        break;
        default:  kind = TK_ERR;          break;
    }

    Token token = tokenize(kind, lexer->line, lexer->column, lexer->offset, 1);
    advance(lexer);
    return token;
}

void lexer_init(Lexer *lexer, const char *source) {
    assert(lexer);
    assert(source);
    lexer->line   = 1;
    lexer->column = 1;
    lexer->offset = source;
}