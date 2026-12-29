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
