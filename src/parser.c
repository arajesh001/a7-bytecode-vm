#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "lexer.h"

// MAIN LOGIC
// expression -> term
// term -> factor ( ( "+" | "-" ) factor )*
// factor -> unary ( ( "*" | "/" ) unary )*
// unary -> ( "-" | "!" ) unary | primary
// primary -> NUM | "true" | "false" | "nil" | "(" expression ")"

typedef struct {
    Lexer lexer;
    Token cur;
    Token prev;
    bool err_flag;
} Parser;

static void advance(Parser* p) {
    p->prev = p->cur;
    p->cur = next_token(&p->lexer);
}

Node* parse(const char* source) {
    // init & get first tok
    Parser p = {0};
    lexer_init(&p.lexer, source);
    advance(&p);

    // TEMP: print every token
    while (p.cur.token_type != TOK_EOF) {
        print_token(&p.cur);
        advance(&p);
    }
    // EOF
    print_token(&p.cur);
    return NULL;
}
