#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>

typedef enum {
    TOK_EOF,
    TOK_ERR,
    TOK_OPEN_PAREN,
    TOK_CLOSE_PAREN,
    TOK_OPEN_BRACE,
    TOK_CLOSE_BRACE,
    TOK_OPEN_BRACKET,
    TOK_CLOSE_BRACKET,
    TOK_COMMA,
    TOK_SEMICOLON,
    TOK_COLON,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH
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
