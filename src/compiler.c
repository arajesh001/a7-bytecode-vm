#include "compiler.h"
#include "ast.h"
#include "chunk.h"
#include "token.h"
#include "value.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Compiler {
    Chunk* chunk;
    bool err_flag;
} Compiler;

// only prints first err (same as parser)
static void err(Compiler* c, int line_num, const char* message) {
    if (c->err_flag) {
        return;
    }
    c->err_flag = true;
    fprintf(stderr, "SyntaxError: line %d: %s\n", line_num, message);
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
            chunk_append(c->chunk, OP_CONST, node->line_num);
            chunk_append(c->chunk, idx, node->line_num);

            break;
        }

        case NODE_UNARY: {
            compile_expr(c, node->as.unary.operand);
            if (node->as.unary.op == TOK_BANG) {
                chunk_append(c->chunk, OP_NOT, node->line_num);
            }
            else {
                chunk_append(c->chunk, OP_NEG, node->line_num);
            }
            break;
        }

        case NODE_BINARY: {
            // left first, so right ends up on top of the stack
            compile_expr(c, node->as.binary.left);
            compile_expr(c, node->as.binary.right);

            switch (node->as.binary.op) {
                case TOK_PLUS:
                    chunk_append(c->chunk, OP_ADD, node->line_num);
                    break;
                case TOK_MINUS:
                    chunk_append(c->chunk, OP_SUB, node->line_num);
                    break;
                case TOK_STAR:
                    chunk_append(c->chunk, OP_MUL, node->line_num);
                    break;
                case TOK_SLASH:
                    chunk_append(c->chunk, OP_DIV, node->line_num);
                    break;
                case TOK_EQUAL_EQUAL:
                    chunk_append(c->chunk, OP_EQ, node->line_num);
                    break;
                case TOK_BANG_EQUAL:
                    chunk_append(c->chunk, OP_EQ, node->line_num);
                    chunk_append(c->chunk, OP_NOT, node->line_num);
                    break;
                case TOK_LESS:
                    chunk_append(c->chunk, OP_LT, node->line_num);
                    break;
                case TOK_LESS_EQUAL:
                    chunk_append(c->chunk, OP_GT, node->line_num);
                    chunk_append(c->chunk, OP_NOT, node->line_num);
                    break;
                case TOK_GREATER:
                    chunk_append(c->chunk, OP_GT, node->line_num);
                    break;
                case TOK_GREATER_EQUAL:
                    chunk_append(c->chunk, OP_LT, node->line_num);
                    chunk_append(c->chunk, OP_NOT, node->line_num);
                    break;
                default:
                    err(c, node->line_num, "operator not supported yet");
                    break;
            }
            break;
        }

        case NODE_BOOL:
            if (node->as.boolean) {
                chunk_append(c->chunk, OP_TRUE, node->line_num);
            }
            else {
                chunk_append(c->chunk, OP_FALSE, node->line_num);
            }
            break;
        case NODE_NIL:
            chunk_append(c->chunk, OP_NIL, node->line_num);
            break;
        // LATER
        case NODE_VARIABLE:
        case NODE_STRING:
        case NODE_CALL:
            err(c, node->line_num, "expression not supported yet");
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

bool compile(const Node* tree, Chunk* chunk) {
    Compiler c = {0};
    c.chunk = chunk;

    // TEMP --> only 1 expr stmt til stmts compiled
    const NodeList* stmts = &tree->as.block.stmts;
    if (stmts->count != 1 || stmts->arr[0]->kind != NODE_EXPR_STMT) {
        err(&c, tree->line_num, "only one expression supported for now");
        return false;
    }

    const Node* stmt = stmts->arr[0];
    compile_expr(&c, stmt->as.expr_stmt.expr);
    chunk_append(chunk, OP_RETURN, stmt->line_num);
    return !c.err_flag;
}
