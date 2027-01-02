#ifndef CHUNK_H
#define CHUNK_H

#include "value.h"
#include <stddef.h>
#include <stdint.h>

// opcodes-->each as 1 byte in chunk
typedef enum {
    OP_CONST,   // followed by 1 byte-->const to push
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_NEG,
    OP_NOT,
    OP_TRUE,    // literals push themselves--> no const needed
    OP_FALSE,
    OP_NIL,
    OP_EQ,
    OP_LT,
    OP_GT,
    OP_GET_LOCAL,   // followed by 1 byte-->slot to copy to top
    OP_SET_LOCAL,   // followed by 1 byte-->slot to store into
    // jumps--> followed by 2 bytes (high, low) = distance from the NEXT instruction
    OP_JUMP,            // forward, always
    OP_JUMP_IF_FALSE,   // forward, only if top of stack is falsy
    OP_LOOP,            // backward, always
    OP_PRINT,   // pop + print w/ newline
    OP_POP,     // discard top of stack
    OP_RETURN
} OpCode;

// {0} is a valid empty chunk
typedef struct Chunk {
    uint8_t* code;
    int* lines;     // lines[i] = src line of code[i]
    size_t count;
    size_t capacity;

    // consts--> grow separately from code
    Value* constants;
    size_t const_count;
    size_t const_capacity;
} Chunk;


void chunk_append(Chunk* chunk, uint8_t byte, int line_num);

// append const,ret idx
size_t add_constant(Chunk* chunk, Value value);

// disassembler--> one instruction per line
void print_chunk(const Chunk* chunk);

// free the arrs + zero chunk (NOT free Chunk)
void free_chunk(Chunk* chunk);

#endif
