#include "tiny.h"

static const char *source_ptr;

void lexer_init(const char *source) {
    source_ptr = source;
}

static Token make_token(TokenType type, const char *start, int length) {
    Token token;
    token.type = type;
    token.text = malloc(length + 1);
    memcpy(token.text, start, length);
    token.text[length] = '\0';
    token.length = length;
    return token;
}

static int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int is_digit(char c) {
    return c >= '0' && c <= '9';
}

Token lexer_next_token() {
    while (*source_ptr && isspace(*source_ptr)) {
        source_ptr++;
    }

    if (*source_ptr == '\0') {
        return make_token(TOKEN_EOF, source_ptr, 0);
    }

    const char *start = source_ptr;

    if (is_alpha(*source_ptr)) {
        while (is_alpha(*source_ptr) || is_digit(*source_ptr)) {
            source_ptr++;
        }
        int length = (int)(source_ptr - start);
        if (strncmp(start, "var", length) == 0 && length == 3) {
            return make_token(TOKEN_VAR, start, length);
        }
        if (strncmp(start, "print", length) == 0 && length == 5) {
            return make_token(TOKEN_PRINT, start, length);
        }
        return make_token(TOKEN_IDENT, start, length);
    }

    if (is_digit(*source_ptr)) {
        while (is_digit(*source_ptr)) {
            source_ptr++;
        }
        return make_token(TOKEN_INT, start, (int)(source_ptr - start));
    }

    source_ptr++;
    switch (*start) {
        case '=': return make_token(TOKEN_EQUALS, start, 1);
        case '+': return make_token(TOKEN_PLUS, start, 1);
        case '-': return make_token(TOKEN_MINUS, start, 1);
        case '*': return make_token(TOKEN_STAR, start, 1);
        case '/': return make_token(TOKEN_SLASH, start, 1);
        case '(': return make_token(TOKEN_LPAREN, start, 1);
        case ')': return make_token(TOKEN_RPAREN, start, 1);
        case ';': return make_token(TOKEN_SEMICOLON, start, 1);
    }

    return make_token(TOKEN_ERROR, start, 1);
}
