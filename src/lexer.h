#ifndef LEXER_H
#define LEXER_H

#include "token.h"

typedef struct {
    const char* start;
    const char* current;
    int line_num;
} Lexer;

void lexer_init(Lexer* lx, const char* buf);
Token next_token(Lexer* lx);

#endif
