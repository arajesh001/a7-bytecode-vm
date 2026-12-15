#include "lexer.h"
#include <stdbool.h>

void lexer_init(Lexer* lx, const char* buf) {
    lx->current = buf;
    lx->start = buf;
    lx->line_num = 1;
}

// helper fn
static Token make_token(Lexer* lx, TokenType type) {
    Token tok;
    tok.token_type = type;
    tok.start = lx->start;
    tok.length = lx->current - lx->start;
    tok.line_num = lx->line_num;
    return tok;
}

// strip fn
static void skip_whitespace(Lexer* lx) {
    // skip space, tab, carriage ret
    while (true) {
        switch (*lx->current) {
            case ' ':
            case '\t':
            case '\r':
                lx->current++;
                continue;
            case '\n':
                lx->line_num++;
                lx->current++;
                continue;
        }
        break;
    }
}


Token next_token(Lexer* lx) {

    // skip w helper
    skip_whitespace(lx);

    // mark start
    lx->start = lx->current;

    // END of str check
    if (*lx->current == '\0') {
        return make_token(lx, TOK_EOF);
    }

    // save & inc
    char c = *lx->current;
    lx->current++;

    // basic cases
    switch (c) {
        case '(':
            return make_token(lx, TOK_OPEN_PAREN);
        case ')':
            return make_token(lx, TOK_CLOSE_PAREN);
        case '{':
            return make_token(lx, TOK_OPEN_BRACE);
        case '}':
            return make_token(lx, TOK_CLOSE_BRACE);
        case '[':
            return make_token(lx, TOK_OPEN_BRACKET);
        case ']':
            return make_token(lx, TOK_CLOSE_BRACKET);
        case ',':
            return make_token(lx, TOK_COMMA);
        case ';':
            return make_token(lx, TOK_SEMICOLON);
        case ':':
            return make_token(lx, TOK_COLON);
        case '+':
            return make_token(lx, TOK_PLUS);
        case '-':
            return make_token(lx, TOK_MINUS);
        case '*':
            return make_token(lx, TOK_STAR);
        case '/':
            return make_token(lx, TOK_SLASH);
    }

    // err if no match
    return make_token(lx, TOK_ERR);
}
