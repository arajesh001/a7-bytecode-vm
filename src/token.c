#include "token.h"
#include <stdio.h>

const char* type_to_name(const TokenType A) {
    switch(A) {
        case TOK_EOF:
            return "EOF";
        case TOK_ERR:
            return "ERR";
        case TOK_OPEN_PAREN:
            return "OPEN_PAREN";
        case TOK_CLOSE_PAREN:
            return "CLOSE_PAREN";
        case TOK_OPEN_BRACE:
            return "OPEN_BRACE";
        case TOK_CLOSE_BRACE:
            return "CLOSE_BRACE";
        case TOK_OPEN_BRACKET:
            return "OPEN_BRACKET";
        case TOK_CLOSE_BRACKET:
            return "CLOSE_BRACKET";
        case TOK_COMMA:
            return "COMMA";
        case TOK_SEMICOLON:
            return "SEMICOLON";
        case TOK_COLON:
            return "COLON";
        case TOK_PLUS:
            return "PLUS";
        case TOK_MINUS:
            return "MINUS";
        case TOK_STAR:
            return "STAR";
        case TOK_SLASH:
            return "SLASH";
    }
    return "UNKNOWN";
}

void print_token(const Token* A) {
    const char* type_str = type_to_name(A->token_type);
    printf("[line %i] %s \"%.*s\"\n", A->line_num, type_str, (int)A->length, A->start);
}
