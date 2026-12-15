#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>

typedef enum {
    TOK_EOF,
    TOK_ERR
} TokenType;


typedef struct {
    TokenType token_type;
    const char* start;
    size_t length;
    int line_num;
} Token;

const char* type_to_name(const TokenType A);
void print_token(const Token* A);

#endif
