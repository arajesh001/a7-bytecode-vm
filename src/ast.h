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
    NODE_NIL
} NodeKind;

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
    } as;
} Node;

Node* make_number_node(int line_num, double number);

Node* make_binary_node(int line_num, TokenType op, Node* left, Node* right);

Node* make_unary_node(int line_num, TokenType op, Node* operand);

Node* make_bool_node(int line_num, bool value);

Node* make_nil_node(int line_num);

// CALLER has to print \n !!! --> for recursion
void print_node(const Node* node);

void free_node(Node* node);

#endif
