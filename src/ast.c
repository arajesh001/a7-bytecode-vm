#include "ast.h"
#include <stdlib.h>
#include <stdio.h>

static Node* allocate(NodeKind kind, int line_num) {
    Node* node = malloc(sizeof(*node));

    // malloc fail
    if (node == NULL) {
        fprintf(stderr, "a7: failed to allocate AST node\n");
        exit(EXIT_FAILURE);
    }

    node->kind = kind;
    node->line_num = line_num;
    return node;
}

Node* make_number_node(int line_num, double number) {
    Node* node = allocate(NODE_NUMBER, line_num);
    node->as.number = number;
    return node;
}

// CALLER has to print \n !!! --> for recursion
void print_node(const Node* node) {
    if (node == NULL) {
        return;
    }

    switch (node->kind) {
        case NODE_NUMBER:
            printf("%.14g", node->as.number);
            break;
    }
}

void free_node(Node* node) {
    free(node);
}
