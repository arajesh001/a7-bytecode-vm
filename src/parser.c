#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "ast.h"
#include "lexer.h"
#include "token.h"

// MAIN LOGIC (general -->specific)
// expression -> or_gate
// or_gate -> and_gate ( "||" and_gate )*
// and_gate -> equality ( "&&" equality )*
// equality -> comparison ( ( "==" | "!=" ) comparison )*
// comparison -> term ( ( "<" | "<=" | ">" | ">=" ) term )*
// term -> factor ( ( "+" | "-" ) factor )*
// factor -> unary ( ( "*" | "/" ) unary )*
// unary -> ( "-" | "!" ) unary | primary
// primary -> NUM | IDENT | STR| "true" | "false" | "nil" | "(" expression ")"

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
    int out_num;

    // fixed eof line # bug
    if (p->cur.token_type == TOK_EOF && p->prev.line_num != 0) {out_num = p->prev.line_num;}
    else {out_num = p->cur.line_num;}

    fprintf(stderr, "SyntaxError: line %d: %s\n", out_num, message);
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
    else if (match(p, TOK_IDENT)) {
        return make_variable_node(p->prev.line_num, p->prev.start, p->prev.length);
    }
    else if (match(p, TOK_STR)) {
        return make_string_node(p->prev.line_num, p->prev.start+1, p->prev.length - 2);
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

static Node* call(Parser* p) {
    Node* callee = primary(p);

    while (match(p, TOK_OPEN_PAREN)) {
        int line_num = p->prev.line_num;
        NodeList args = {0};

        //nonempty args
        if (p->cur.token_type != TOK_CLOSE_PAREN) {
            Node* expr = expression(p);
            node_list_append(&args, expr);
        }

        while (match(p, TOK_COMMA)) {
            Node* arg_n = expression(p);
            node_list_append(&args, arg_n);
        }

        // empty + closing check
        if (!match(p, TOK_CLOSE_PAREN)) {
            err(p, "expected ')' after args");
        }

        callee = make_call_node(line_num, callee, args);
    }
    return callee;
}

static Node* unary(Parser* p) {
    if (match(p, TOK_BANG) || match(p, TOK_MINUS)) {
        Token op = p->prev;
        Node* operand = unary(p);
        return make_unary_node(op.line_num, op.token_type, operand);
    }
    return call(p);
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

static Node* comparison(Parser* p) {
    Node* left = term(p);
    while (match(p, TOK_GREATER) ||
           match(p, TOK_GREATER_EQUAL) ||
           match(p, TOK_LESS) ||
           match(p, TOK_LESS_EQUAL)) {
        Token op = p->prev;
        Node* right = term(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}

static Node* equality(Parser* p) {
    Node* left = comparison(p);
    while (match(p, TOK_EQUAL_EQUAL) || match(p, TOK_BANG_EQUAL)) {
        Token op = p->prev;
        Node* right = comparison(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}

static Node* and_gate(Parser* p) {
    Node* left = equality(p);
    while (match(p, TOK_AND_AND)) {
        Token op = p->prev;
        Node* right = equality(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}

static Node* or_gate(Parser* p) {
    Node* left = and_gate(p);
    while (match(p, TOK_OR_OR)) {
        Token op = p->prev;
        Node* right = and_gate(p);
        left = make_binary_node(op.line_num, op.token_type, left, right);
    }
    return left;
}


static Node* expression(Parser* p) {
    return or_gate(p);
}

static Node* expr_stmt(Parser* p) {
    int line = p->cur.line_num;
    Node* expr = expression(p);

    if (p->cur.token_type == TOK_EQUAL) {
        if (expr != NULL && expr->kind != NODE_VARIABLE) {
            err(p, "invalid assignment target");
        }
    }

    // assign case
    if (match(p, TOK_EQUAL)) {
        Node* val = expression(p);

        if (!match(p, TOK_SEMICOLON)) {
            err(p, "expected ';'");
        }
        return make_assign_node(line, expr, val);
    }

    // reg case
    else if (!match(p, TOK_SEMICOLON)) {
        err(p, "expected ';'");
    }
    return make_expr_stmt_node(line, expr);
}

static Node* local_stmt(Parser* p) {
    int line = p->prev.line_num;
    if (!match(p, TOK_IDENT)) {
        err(p, "expected variable name");
    }
    Token name = p->prev;
    if (!match(p, TOK_EQUAL)) {
        err(p, "expected '='");
    }
    Node* expr = expression(p);
    if (!match(p, TOK_SEMICOLON)) {
        err(p, "expected ';'");
    }
    return make_local_node(line, name.start, name.length, expr);
}

// fwd for if_stmt
static Node* stmt_list(Parser* p, TokenType stop);

// block helper fn
static Node* block(Parser* p) {
    if (!match(p, TOK_OPEN_BRACE)) {
        err(p, "expected '{'");
    }
    Node* s_list = stmt_list(p, TOK_CLOSE_BRACE);
    if (!match(p, TOK_CLOSE_BRACE)) {
        err(p, "expected '}'");
    }
    return s_list;
}

static Node* if_stmt(Parser* p) {
    int line = p->prev.line_num;

    // if cond
    Node* cond = expression(p);

    // if block {...}
    Node* s_list = block(p);

    // else branch
    Node* else_branch = NULL;
    if (match(p, TOK_ELSE)) {

        // else if
        if (match(p, TOK_IF)) {
            else_branch = if_stmt(p);
        }

        // else
        else {
            else_branch = block(p);
        }
    }

    return make_if_node(line, cond, s_list, else_branch);
}

static Node* while_stmt(Parser* p) {
    int line = p->prev.line_num;

    // while cond
    Node* cond = expression(p);

    // block
    Node* s_list = block(p);

    return make_while_node(line, cond, s_list);
}

static Node* stmt(Parser* p) {
    // later: while, fn, return get checked here first
    if (match(p, TOK_WHILE)) {
        return while_stmt(p);
    }
    if(match(p, TOK_IF)) {
        return if_stmt(p);
    }
    if (match(p, TOK_LOCAL)) {
        return local_stmt(p);
    }
    return expr_stmt(p);
}

static Node* stmt_list(Parser* p, TokenType stop) {
    NodeList stmts = {0};
    int line = p->cur.line_num;
    while (p->cur.token_type != stop &&
           p->cur.token_type != TOK_EOF &&
           !p->err_flag) {
        node_list_append(&stmts, stmt(p));
    }
    return make_block_node(line, stmts);
}

Node* parse(const char* source) {
    // init & get first tok
    Parser p = {0};
    lexer_init(&p.lexer, source);
    advance(&p);

    Node* ans = stmt_list(&p, TOK_EOF);

    // error case
    if (p.err_flag) {
        free_node(ans);
        return NULL;
    }
    return ans;
}
