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
        case TOK_EQUAL:
            return "EQUAL";
        case TOK_EQUAL_EQUAL:
            return "EQUAL_EQUAL";
        case TOK_BANG:
            return "BANG";
        case TOK_BANG_EQUAL:
            return "BANG_EQUAL";
        case TOK_LESS:
            return "LESS";
        case TOK_LESS_EQUAL:
            return "LESS_EQUAL";
        case TOK_GREATER:
            return "GREATER";
        case TOK_GREATER_EQUAL:
            return "GREATER_EQUAL";
        case TOK_AND_AND:
            return "AND_AND";
        case TOK_OR_OR:
            return "OR_OR";
        case TOK_NUM:
            return "NUM";
        case TOK_IDENT:
            return "IDENT";
        case TOK_LOCAL:
            return "LOCAL";
        case TOK_FN:
            return "FN";
        case TOK_RETURN:
            return "RETURN";
        case TOK_IF:
            return "IF";
        case TOK_ELSE:
            return "ELSE";
        case TOK_WHILE:
            return "WHILE";
        case TOK_FOR:
            return "FOR";
        case TOK_IN:
            return "IN";
        case TOK_BREAK:
            return "BREAK";
        case TOK_TRUE:
            return "TRUE";
        case TOK_FALSE:
            return "FALSE";
        case TOK_NIL:
            return "NIL";
        case TOK_STR:
            return "STR";
    }
    return "UNKNOWN";
}

void print_token(const Token* A) {
    const char* type_str = type_to_name(A->token_type);
    printf("[line %i] %s \"%.*s\"\n", A->line_num, type_str, (int)A->length, A->start);
}
