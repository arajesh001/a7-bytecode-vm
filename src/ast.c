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

void node_list_append(NodeList* nodelist, Node* node) {
    // start at 8
    if (nodelist->capacity == 0) {
        nodelist->capacity = 8;
        nodelist->arr = malloc(nodelist->capacity * sizeof(*nodelist->arr));

        // malloc fail
        if (nodelist->arr == NULL) {
            fprintf(stderr, "a7: failed to allocate AST node list\n");
            exit(EXIT_FAILURE);
        }
    }

    // double if full
    else if (nodelist->count == nodelist->capacity) {
        nodelist->capacity *= 2;
        nodelist->arr = realloc(nodelist->arr, nodelist->capacity * sizeof(*nodelist->arr));

        // realloc fail
        if (nodelist->arr == NULL) {
            fprintf(stderr, "a7: failed to allocate AST node list\n");
            exit(EXIT_FAILURE);
        }
    }

    // append
    nodelist->arr[nodelist->count] = node;
    nodelist->count++;
    return;
}

Node* make_number_node(int line_num, double number) {
    Node* node = allocate(NODE_NUMBER, line_num);
    node->as.number = number;
    return node;
}

Node* make_binary_node(int line_num, TokenType op, Node* left, Node* right) {
    Node* node = allocate(NODE_BINARY, line_num);
    node->as.binary.op = op;
    node->as.binary.left = left;
    node->as.binary.right = right;
    return node;
}

Node* make_unary_node(int line_num, TokenType op, Node* operand) {
    Node* node = allocate(NODE_UNARY, line_num);
    node->as.unary.op = op;
    node->as.unary.operand = operand;
    return node;
}

Node* make_bool_node(int line_num, bool value){
    Node* node = allocate(NODE_BOOL, line_num);
    node->as.boolean = value;
    return node;
}

Node* make_nil_node(int line_num) {
    Node* node = allocate(NODE_NIL, line_num);
    return node;
}


Node* make_variable_node(int line_num, const char* start, size_t length) {
    Node* node = allocate(NODE_VARIABLE, line_num);
    node->as.variable.start = start;
    node->as.variable.length = length;
    return node;
}

Node* make_string_node(int line_num, const char* start, size_t length) {
    Node* node = allocate(NODE_STRING, line_num);
    node->as.string.start = start;
    node->as.string.length = length;
    return node;
}

Node* make_call_node(int line_num, Node* callee, NodeList args) {
    Node* node = allocate(NODE_CALL, line_num);
    node->as.call.callee = callee;
    node->as.call.args = args;
    return node;
}

Node* make_block_node(int line_num, NodeList stmts) {
    Node* node = allocate(NODE_BLOCK, line_num);
    node->as.block.stmts = stmts;
    return node;
}

Node* make_expr_stmt_node(int line_num, Node* expr) {
    Node* node = allocate(NODE_EXPR_STMT, line_num);
    node->as.expr_stmt.expr = expr;
    return node;
}

Node* make_local_node(int line_num, const char* start, size_t length, Node* value) {
    Node* node = allocate(NODE_LOCAL, line_num);
    node->as.local.start = start;
    node->as.local.length = length;
    node->as.local.value = value;
    return node;
}

Node* make_assign_node(int line_num, Node* target, Node* value) {
    Node* node = allocate(NODE_ASSIGN, line_num);
    node->as.assign.target = target;
    node->as.assign.value = value;
    return node;
}

Node* make_if_node(int line_num, Node* cond, Node* then_branch, Node* else_branch) {
    Node* node = allocate(NODE_IF, line_num);
    node->as.if_stmt.cond = cond;
    node->as.if_stmt.then_branch = then_branch;
    node->as.if_stmt.else_branch = else_branch;
    return node;
}

Node* make_while_node(int line_num, Node* cond, Node* body) {
    Node* node = allocate(NODE_WHILE, line_num);
    node->as.while_stmt.cond = cond;
    node->as.while_stmt.body = body;
    return node;
}


// op to symbol helper fn
static const char* op_to_symbol(TokenType op) {
    switch (op) {
        case TOK_PLUS:
            return "+";
        case TOK_MINUS:
            return "-";
        case TOK_STAR:
            return "*";
        case TOK_SLASH:
            return "/";
        case TOK_BANG:
            return "!";
        case TOK_EQUAL_EQUAL:
            return "==";
        case TOK_BANG_EQUAL:
            return "!=";
        case TOK_LESS:
            return "<";
        case TOK_LESS_EQUAL:
            return "<=";
        case TOK_GREATER:
            return ">";
        case TOK_GREATER_EQUAL:
            return ">=";
        case TOK_AND_AND:
            return "&&";
        case TOK_OR_OR:
            return "||";
        // to skip warnings for now
        default:
            return "?";
    }
}

// use recursion to print nested binary exprs
static void print_binary(const Node* node) {
    printf("(%s ", op_to_symbol(node->as.binary.op));

    // use print NODE (not binary) cuz we need to recheck if binary expr
    print_node(node->as.binary.left);
    printf(" ");
    print_node(node->as.binary.right);
    printf(")");
}

static void print_unary(const Node* node) {
    printf("(%s ", op_to_symbol(node->as.unary.op));

    // use print NODE (not unary) cuz we need to recheck if unary expr
    print_node(node->as.unary.operand);
    printf(")");
}

static void print_call(const Node* node) {
    printf("(call ");
    print_node(node->as.call.callee);
    for (size_t i = 0; i < node->as.call.args.count; i++) {
        printf(" ");
        print_node(node->as.call.args.arr[i]);
    }
    printf(")");
}

static void print_block(const Node* node) {
    printf("(block");
    for (size_t i = 0; i < node->as.block.stmts.count; i++) {
        printf(" ");
        print_node(node->as.block.stmts.arr[i]);
    }
    printf(")");
}

static void print_local(const Node* node) {
    printf("(local %.*s ", (int)node->as.local.length, node->as.local.start);
    print_node(node->as.local.value);
    printf(")");
}

static void print_assign(const Node* node) {
    printf("(assign ");
    print_node(node->as.assign.target);
    printf(" ");
    print_node(node->as.assign.value);
    printf(")");
}

static void print_if(const Node* node) {
    printf("(if ");
    print_node(node->as.if_stmt.cond);
    printf(" ");
    print_node(node->as.if_stmt.then_branch);

    // else optional
    if (node->as.if_stmt.else_branch != NULL) {
        printf(" ");
        print_node(node->as.if_stmt.else_branch);
    }
    printf(")");
}

static void print_while(const Node* node) {
    printf("(while ");
    print_node(node->as.while_stmt.cond);
    printf(" ");
    print_node(node->as.while_stmt.body);
    printf(")");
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
        case NODE_BINARY:
            print_binary(node);
            break;
        case NODE_UNARY:
            print_unary(node);
            break;
        case NODE_BOOL:
            printf("%s", node->as.boolean ? "true" : "false");
            break;
        case NODE_NIL:
            printf("nil");
            break;
        case NODE_VARIABLE:
            printf("%.*s", (int)node->as.variable.length, node->as.variable.start);
            break;
        case NODE_STRING:
            printf("\"%.*s\"", (int)node->as.string.length, node->as.string.start);
            break;
        case NODE_CALL:
            print_call(node);
            break;
        case NODE_BLOCK:
            print_block(node);
            break;
        case NODE_EXPR_STMT:
            print_node(node->as.expr_stmt.expr);
            break;
        case NODE_LOCAL:
            print_local(node);
            break;
        case NODE_ASSIGN:
            print_assign(node);
            break;
        case NODE_IF:
            print_if(node);
            break;
        case NODE_WHILE:
            print_while(node);
            break;
    }
}

static void free_binary_node(Node* node) {
    free_node(node->as.binary.left);
    free_node(node->as.binary.right);
    free(node);
}

static void free_unary_node(Node* node) {
    free_node(node->as.unary.operand);
    free(node);
}

static void free_call_node(Node* node) {
    // free callee
    free_node(node->as.call.callee);

    // free all args in arr
    for (size_t i = 0; i < node->as.call.args.count; i++) {
        free_node(node->as.call.args.arr[i]);
    }
    // free struct fields
    free(node->as.call.args.arr);
    free(node);
}

static void free_block_node(Node* node) {
    // free all args in arr
    for (size_t i = 0; i < node->as.block.stmts.count; i++) {
        free_node(node->as.block.stmts.arr[i]);
    }
    // free struct fields
    free(node->as.block.stmts.arr);
    free(node);
}

static void free_expr_stmt_node(Node* node) {
    free_node(node->as.expr_stmt.expr);
    free(node);
}

static void free_local_node(Node* node) {
    // name pts into src --> only value is freed
    free_node(node->as.local.value);
    free(node);
}

static void free_assign_node(Node* node) {
    free_node(node->as.assign.target);
    free_node(node->as.assign.value);
    free(node);
}

static void free_if_node(Node* node) {
    free_node(node->as.if_stmt.cond);
    free_node(node->as.if_stmt.then_branch);
    free_node(node->as.if_stmt.else_branch);
    free(node);
}

static void free_while_node(Node* node) {
    free_node(node->as.while_stmt.cond);
    free_node(node->as.while_stmt.body);
    free(node);
}

void free_node(Node* node) {
    if (node == NULL) {
        return;
    }

    switch (node->kind) {
        case NODE_BINARY:
            free_binary_node(node);
            break;
        case NODE_UNARY:
            free_unary_node(node);
            break;
        case NODE_NUMBER:
        case NODE_BOOL:
        case NODE_NIL:
        case NODE_VARIABLE:
        case NODE_STRING:
            free(node);
            break;
        case NODE_CALL:
            free_call_node(node);
            break;
        case NODE_BLOCK:
            free_block_node(node);
            break;
        case NODE_EXPR_STMT:
            free_expr_stmt_node(node);
            break;
        case NODE_LOCAL:
            free_local_node(node);
            break;
        case NODE_ASSIGN:
            free_assign_node(node);
            break;
        case NODE_IF:
            free_if_node(node);
            break;
        case NODE_WHILE:
            free_while_node(node);
            break;
    }
}
