#include "chunk.h"
#include <stdlib.h>
#include <stdio.h>


void chunk_append(Chunk* chunk, uint8_t byte, int line_num) {
    // start at 8
    if (chunk->capacity == 0) {
        chunk->capacity = 8;
        chunk->code = malloc(chunk->capacity * sizeof(*chunk->code));
        chunk->lines = malloc(chunk->capacity * sizeof(*chunk->lines));

        // malloc fail
        if (chunk->code == NULL || chunk->lines == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // double if full
    else if (chunk->count == chunk->capacity) {
        chunk->capacity *= 2;
        chunk->code = realloc(chunk->code, chunk->capacity * sizeof(*chunk->code));
        chunk->lines = realloc(chunk->lines, chunk->capacity * sizeof(*chunk->lines));

        // realloc fail
        if (chunk->code == NULL || chunk->lines == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // append
    chunk->code[chunk->count] = byte;
    chunk->lines[chunk->count] = line_num;
    chunk->count++;
}

size_t add_constant(Chunk* chunk, Value value) {
    // start at 8
    if (chunk->const_capacity == 0) {
        chunk->const_capacity = 8;
        chunk->constants = malloc(chunk->const_capacity * sizeof(*chunk->constants));

        // malloc fail
        if (chunk->constants == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // double if full
    else if (chunk->const_count == chunk->const_capacity) {
        chunk->const_capacity *= 2;
        chunk->constants = realloc(chunk->constants, chunk->const_capacity * sizeof(*chunk->constants));

        // realloc fail
        if (chunk->constants == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // append
    chunk->constants[chunk->const_count] = value;
    chunk->const_count++;
    return chunk->const_count - 1;
}

// NO default --> -Wswitch catches missing names
static const char* opcode_to_name(OpCode op) {
    switch (op) {
        case OP_CONST:  return "OP_CONST";
        case OP_ADD:    return "OP_ADD";
        case OP_SUB:    return "OP_SUB";
        case OP_MUL:    return "OP_MUL";
        case OP_DIV:    return "OP_DIV";
        case OP_NEG:    return "OP_NEG";
        case OP_NOT:    return "OP_NOT";
        case OP_TRUE:   return "OP_TRUE";
        case OP_FALSE:  return "OP_FALSE";
        case OP_NIL:    return "OP_NIL";
        case OP_EQ:     return "OP_EQ";
        case OP_LT:     return "OP_LT";
        case OP_GT:     return "OP_GT";
        case OP_GET_LOCAL: return "OP_GET_LOCAL";
        case OP_SET_LOCAL: return "OP_SET_LOCAL";
        case OP_JUMP:   return "OP_JUMP";
        case OP_JUMP_IF_FALSE: return "OP_JUMP_IF_FALSE";
        case OP_LOOP:   return "OP_LOOP";
        case OP_PRINT:  return "OP_PRINT";
        case OP_POP:    return "OP_POP";
        case OP_RETURN: return "OP_RETURN";
    }
    return "UNKNOWN";
}

void print_chunk(const Chunk* chunk) {
    size_t i = 0;

    while (i < chunk->count) {
        OpCode op = chunk->code[i];

        // offset, line, name
        printf("%04zu  line %-4d  ", i, chunk->lines[i]);

        // OP_CONST--> 2 bytes(opcode, idx)
        if (op == OP_CONST) {
            uint8_t idx = chunk->code[i + 1];
            printf("%-10s %3d  (", opcode_to_name(op), idx);
            print_value(chunk->constants[idx]);
            printf(")\n");
            i += 2;
        }

        // locals--> 2 bytes(opcode, slot)
        else if (op == OP_GET_LOCAL || op == OP_SET_LOCAL) {
            printf("%-12s %d\n", opcode_to_name(op), chunk->code[i + 1]);
            i += 2;
        }

        // jumps--> 3 bytes(opcode, high, low), prints where it lands
        else if (op == OP_JUMP || op == OP_JUMP_IF_FALSE || op == OP_LOOP) {
            size_t dist = ((size_t)chunk->code[i + 1] << 8) | chunk->code[i + 2];
            size_t next = i + 3;
            size_t target = (op == OP_LOOP) ? next - dist : next + dist;
            printf("%-16s -> %04zu\n", opcode_to_name(op), target);
            i += 3;
        }

        // everything else: 1 byte
        else {
            printf("%s\n", opcode_to_name(op));
            i++;
        }
    }
}

// chunk owns its arrs
void free_chunk(Chunk* chunk) {
    free(chunk->code);
    free(chunk->lines);
    free(chunk->constants);
    chunk->constants = NULL;
    chunk->code = NULL;
    chunk->lines = NULL;
    chunk->const_capacity = 0;
    chunk->const_count = 0;
    chunk->capacity = 0;
    chunk->count = 0;
}
