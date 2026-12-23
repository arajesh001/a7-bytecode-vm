#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "ast.h"
#include "lexer.h"
#include "token.h"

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

static bool match(Parser* p, TokenType type) {
    if (p->cur.token_type == type) {
        advance(p);
        return true;
    }
    return false;
}

static Node* primary(Parser* p) {
    if (match(p, TOK_TRUE)){
        return make_bool_node(p->prev.line_num, true);
    }
    else if (match(p, TOK_FALSE)){
        return make_bool_node(p->prev.line_num, false);
    }
    else if (match(p, TOK_NIL)){
        return make_nil_node(p->prev.line_num);
    }
    else {
        // TEMP
        return NULL;
    }
}

Node* parse(const char* source) {
    // init & get first tok
    Parser p = {0};
    lexer_init(&p.lexer, source);
    advance(&p);

    return primary(&p);
}
