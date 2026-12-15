#include "token.h"
#include <stdio.h>

const char* type_to_name(const TokenType A) {
    switch(A) {
        case TOK_EOF:
            return "EOF";
        case TOK_ERR:
            return "ERR";
    }
    return "UNKNOWN";
}

void print_token(const Token* A) {
    const char* type_str = type_to_name(A->token_type);
    printf("[line %i] %s \"%.*s\"\n", A->line_num, type_str, (int)A->length, A->start);
}
