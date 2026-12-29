#ifndef AST_H
#define AST_H

#include "token.h"
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    NODE_NUMBER,
    NODE_BINARY,
    NODE_UNARY,
    NODE_BOOL,
    NODE_NIL,
    NODE_VARIABLE,
    NODE_STRING,
    NODE_CALL,
    NODE_BLOCK,
    NODE_EXPR_STMT,
    NODE_LOCAL,
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE
} NodeKind;

struct Node;

typedef struct NodeList {
    struct Node** arr;
    size_t count;
    size_t capacity;
} NodeList;

typedef struct Node {
    NodeKind kind;
    int line_num;
    union {
        double number;
        struct {
            TokenType op;
            struct Node* left;
            struct Node* right;
        } binary;
        struct {
            TokenType op;
            struct Node* operand;
        } unary;
        bool boolean;
        struct {
            const char* start;
            size_t length;
        } variable;
        struct {
            const char* start;
            size_t length;
        } string;
        struct {
            struct Node* callee;
            NodeList args;
        } call;
        struct {
            NodeList stmts;
        } block;
        struct {
            struct Node* expr;
        } expr_stmt;
        struct {
            const char* start;
            size_t length;
            struct Node* value;
        } local;
        struct {
            struct Node* target;
            struct Node* value;
        } assign;
        struct {
            struct Node* cond;
            struct Node* then_branch;
            // NULL -->if no else
            struct Node* else_branch;
        } if_stmt;
        struct {
            struct Node* cond;
            struct Node* body;
        } while_stmt;
    } as;
} Node;

void node_list_append(NodeList* nodelist, Node* node);

Node* make_number_node(int line_num, double number);

Node* make_binary_node(int line_num, TokenType op, Node* left, Node* right);

Node* make_unary_node(int line_num, TokenType op, Node* operand);

Node* make_bool_node(int line_num, bool value);

Node* make_nil_node(int line_num);

Node* make_variable_node(int line_num, const char* start, size_t length);

Node* make_string_node(int line_num, const char* start, size_t length);

Node* make_call_node(int line_num, Node* callee, NodeList args);

Node* make_block_node(int line_num, NodeList stmts);

Node* make_expr_stmt_node(int line_num, Node* expr);

Node* make_local_node(int line_num, const char* start, size_t length, Node* value);

Node* make_assign_node(int line_num, Node* target, Node* value);

// else_branch --> 1) NULL, 2)block, 3)another if node
Node* make_if_node(int line_num, Node* cond, Node* then_branch, Node* else_branch);

Node* make_while_node(int line_num, Node* cond, Node* body);

// CALLER has to print \n !!! --> for recursion
void print_node(const Node* node);

void free_node(Node* node);

#endif
