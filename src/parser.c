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

// fwd dec
static Node* expression(Parser* p);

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

static void err(Parser* p, const char* message) {
    if (p->err_flag) {
        return;
    }
    p->err_flag = true;
    fprintf(stderr, "SyntaxError: line %d: %s\n", p->cur.line_num, message);
}

static double token_to_double(Token tok) {
    char* txt = malloc(tok.length+1);
    if (txt == NULL) {
        fprintf(stderr, "a7: failed to allocate double\n");
        exit(EXIT_FAILURE);
    }

    // build a null terminated str for strtod fn
    memcpy(txt, tok.start, tok.length);
    txt[tok.length] = '\0';

    double val = strtod(txt, NULL);
    free(txt);
    return val;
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
    else if (match(p, TOK_NUM)){
        return make_number_node(p->prev.line_num, token_to_double(p->prev));
    }
    else if (match(p, TOK_OPEN_PAREN)) {
        Node* inside = expression(p);
        if (!match(p, TOK_CLOSE_PAREN)) {
            err(p, "expected ')'");
        }
        return inside;
    }
    else {
        // TEMP
        err(p, "expected expression");
        return NULL;
    }
}

static Node* unary(Parser* p) {
    if (match(p, TOK_BANG) || match(p, TOK_MINUS)) {
        Token op = p->prev;
        Node* operand = unary(p);
        return make_unary_node(op.line_num, op.token_type, operand);
    }
    return primary(p);
}

static Node* factor(Parser* p) {
    Node* left = unary(p);
    while (match(p, TOK_STAR) || match(p, TOK_SLASH)) {
        Token op = p->prev;
        Node* right = unary(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}

static Node* term(Parser* p) {
    Node* left = factor(p);
    while (match(p, TOK_PLUS) || match(p, TOK_MINUS)) {
        Token op = p->prev;
        Node* right = factor(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}

static Node* expression(Parser* p) {
    return term(p);
}

Node* parse(const char* source) {
    // init & get first tok
    Parser p = {0};
    lexer_init(&p.lexer, source);
    advance(&p);

    Node* ans = expression(&p);

    // eof check
    if (p.cur.token_type != TOK_EOF) {
        err(&p, "expected end of file");
    }

    // error case
    if (p.err_flag) {
        free_node(ans);
        return NULL;
    }
    return ans;
}
