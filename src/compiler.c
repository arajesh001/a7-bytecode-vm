#include "compiler.h"
#include "ast.h"
#include "chunk.h"
#include "token.h"
#include "value.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCALS 256

typedef struct Local {
    const char* start;
    size_t length;
} Local;

typedef struct Compiler {
    Chunk* chunk;
    bool err_flag;
    Local locals[MAX_LOCALS];
    int locals_count;
} Compiler;

// only prints first err (same as parser)
static void err(Compiler* c, int line_num, const char* message) {
    if (c->err_flag) {
        return;
    }
    c->err_flag = true;
    fprintf(stderr, "SyntaxError: line %d: %s\n", line_num, message);
}

static void emit_byte(Compiler* c, uint8_t byte, int line_num) {
    chunk_append(c->chunk, byte, line_num);
}

static bool is_print(const Node* callee) {
    // memcmp since not null term.
    return callee->kind == NODE_VARIABLE
        && callee->as.variable.length == strlen("print")
        && memcmp(callee->as.variable.start, "print", strlen("print")) == 0;
}

static int local_idx(Compiler* c, const char* start, size_t length) {
    for (int i = c->locals_count - 1; i >= 0; i--) {
        if (c->locals[i].length == length
            && memcmp(c->locals[i].start, start, length) == 0) {
                return i;
            }
    }
    return -1;
}

// RULE:leaves exactly 1 val on stack
static void compile_expr(Compiler* c, const Node* node) {
    switch (node->kind) {
        case NODE_NUMBER: {
            // double --> runtime Value, store in constants
            Value val = make_number_value(node->as.number);
            size_t idx = add_constant(c->chunk, val);

            // idx must fit 1 byte
            if (idx > 255) {
                err(c, node->line_num, "too many constants");
                break;
            }

            // 2 bytes--> opcode & const to push
            emit_byte(c, OP_CONST, node->line_num);
            emit_byte(c, idx, node->line_num);

            break;
        }

        case NODE_UNARY: {
            compile_expr(c, node->as.unary.operand);
            if (node->as.unary.op == TOK_BANG) {
                emit_byte(c, OP_NOT, node->line_num);
            }
            else {
                emit_byte(c, OP_NEG, node->line_num);
            }
            break;
        }

        case NODE_BINARY: {
            // left first, so right ends up on top of the stack
            compile_expr(c, node->as.binary.left);
            compile_expr(c, node->as.binary.right);

            switch (node->as.binary.op) {
                case TOK_PLUS:
                    emit_byte(c, OP_ADD, node->line_num);
                    break;
                case TOK_MINUS:
                    emit_byte(c, OP_SUB, node->line_num);
                    break;
                case TOK_STAR:
                    emit_byte(c, OP_MUL, node->line_num);
                    break;
                case TOK_SLASH:
                    emit_byte(c, OP_DIV, node->line_num);
                    break;
                case TOK_EQUAL_EQUAL:
                    emit_byte(c, OP_EQ, node->line_num);
                    break;
                case TOK_BANG_EQUAL:
                    emit_byte(c, OP_EQ, node->line_num);
                    emit_byte(c, OP_NOT, node->line_num);
                    break;
                case TOK_LESS:
                    emit_byte(c, OP_LT, node->line_num);
                    break;
                case TOK_LESS_EQUAL:
                    emit_byte(c, OP_GT, node->line_num);
                    emit_byte(c, OP_NOT, node->line_num);
                    break;
                case TOK_GREATER:
                    emit_byte(c, OP_GT, node->line_num);
                    break;
                case TOK_GREATER_EQUAL:
                    emit_byte(c, OP_LT, node->line_num);
                    emit_byte(c, OP_NOT, node->line_num);
                    break;
                default:
                    err(c, node->line_num, "operator not supported yet");
                    break;
            }
            break;
        }

        case NODE_BOOL:
            if (node->as.boolean) {
                emit_byte(c, OP_TRUE, node->line_num);
            }
            else {
                emit_byte(c, OP_FALSE, node->line_num);
            }
            break;
        case NODE_NIL:
            emit_byte(c, OP_NIL, node->line_num);
            break;
        // LATER
        case NODE_VARIABLE: {
            int idx = local_idx(c, node->as.variable.start, node->as.variable.length);
            if (idx == -1) {
                err(c, node->line_num, "undeclared variable");
                break;
            }
            emit_byte(c, OP_GET_LOCAL, node->line_num);
            emit_byte(c, idx, node->line_num);
            break;
        }
        case NODE_STRING:
            err(c, node->line_num, "expression not supported yet");
            break;

        case NODE_CALL:
            // only print til functions exist
            if (!is_print(node->as.call.callee)) {
                err(c, node->line_num, "calls not supported yet");
                break;
            }
            if (node->as.call.args.count != 1) {
                err(c, node->line_num, "invalid number of arguments");
                break;
            }
            compile_expr(c, node->as.call.args.arr[0]);
            emit_byte(c, OP_PRINT, node->line_num);

            // expr MUST leave a val
            emit_byte(c, OP_NIL, node->line_num);
            break;

        // stmts, never inside an expression
        case NODE_BLOCK:
        case NODE_EXPR_STMT:
        case NODE_LOCAL:
        case NODE_ASSIGN:
        case NODE_IF:
        case NODE_WHILE:
            err(c, node->line_num, "expected expression");
            break;
    }
}

// RULE: leaves the stack as it found it
static void compile_stmt(Compiler* c, const Node* node) {
    switch (node->kind) {
        case NODE_EXPR_STMT:
            compile_expr(c, node->as.expr_stmt.expr);
            emit_byte(c, OP_POP, node->line_num);
            break;
        case NODE_LOCAL:
            if (local_idx(c, node->as.local.start, node->as.local.length) != -1) {
                err(c, node->line_num, "variable already declared");
                break;
            }
            if (c->locals_count == MAX_LOCALS) {
                err(c, node->line_num, "too many local variables");
                break;
            }
            compile_expr(c, node->as.local.value);
            c->locals[c->locals_count].start = node->as.local.start;
            c->locals[c->locals_count].length = node->as.local.length;
            c->locals_count++;
            break;
        case NODE_ASSIGN: {
            int idx = local_idx(c, node->as.assign.target->as.variable.start, node->as.assign.target->as.variable.length);
            if (idx == -1) {
                err(c, node->line_num, "assignment to undeclared variable");
                break;
            }
            compile_expr(c, node->as.assign.value);
            emit_byte(c, OP_SET_LOCAL, node->line_num);
            emit_byte(c, idx, node->line_num);
            break;
        }
        // LATER
        case NODE_BLOCK:
        case NODE_IF:
        case NODE_WHILE:
            err(c, node->line_num, "statement not supported yet");
            break;

        // exprs, always wrapped in NODE_EXPR_STMT
        case NODE_NUMBER:
        case NODE_UNARY:
        case NODE_BINARY:
        case NODE_BOOL:
        case NODE_NIL:
        case NODE_VARIABLE:
        case NODE_STRING:
        case NODE_CALL:
            err(c, node->line_num, "expected statement");
            break;
    }
}

bool compile(const Node* tree, Chunk* chunk) {
    Compiler c = {0};
    c.chunk = chunk;

    const NodeList* stmts = &tree->as.block.stmts;
    for (size_t i = 0; i < stmts->count; i++) {
        if (c.err_flag) {
            break;
        }
        const Node* stmt = stmts->arr[i];
        compile_stmt(&c, stmt);
    }
    emit_byte(&c, OP_RETURN, tree->line_num);
    return !c.err_flag;
}
