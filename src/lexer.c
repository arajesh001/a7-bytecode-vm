#include "lexer.h"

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

Token next_token(Lexer* lx) {
    lx->start = lx->current;

    if (*lx->current == '\0') {
        return make_token(lx, TOK_EOF);
    }

    lx->current++;
    return make_token(lx, TOK_ERR);
}
