#ifndef AST_H
#define AST_H

#include "token.h"
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    NODE_NUMBER
} NodeKind;

typedef struct Node {
    NodeKind kind;
    int line_num;
    union {
        double number;
    } as;
} Node;

Node* make_number_node(int line_num, double number);

void print_node(const Node* node);

void free_node(Node* node);

#endif
