#include "chunk.h"
#include <stdlib.h>
#include <stdio.h>


void chunk_append(Chunk* chunk, uint8_t byte) {
    // start at 8
    if (chunk->capacity == 0) {
        chunk->capacity = 8;
        chunk->code = malloc(chunk->capacity * sizeof(*chunk->code));

        // malloc fail
        if (chunk->code == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // double if full
    else if (chunk->count == chunk->capacity) {
        chunk->capacity *= 2;
        chunk->code = realloc(chunk->code, chunk->capacity * sizeof(*chunk->code));

        // realloc fail
        if (chunk->code == NULL) {
            fprintf(stderr, "a7: failed to allocate chunk\n");
            exit(EXIT_FAILURE);
        }
    }

    // append
    chunk->code[chunk->count] = byte;
    chunk->count++;
}

// chunk owns its arrs
void free_chunk(Chunk* chunk) {
    free(chunk->code);
    chunk->code = NULL;
    chunk->capacity = 0;
    chunk->count = 0;
}
