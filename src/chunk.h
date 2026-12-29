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
    OP_RETURN
} OpCode;

// {0} is a valid empty chunk
typedef struct Chunk {
    uint8_t* code;
    size_t count;
    size_t capacity;
    // LATER--> line per code byte, constants (Values)
} Chunk;


void chunk_append(Chunk* chunk, uint8_t byte);

// free the arrays + zero the chunk (NOT free the Chunk)
void free_chunk(Chunk* chunk);

#endif
