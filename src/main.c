#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "lexer.h"
#include "token.h"

// allocates a string in the heap which caller has to free
static char* read_file(const char* filename) {

    // initalize to be safe
    char* data = NULL;

    // open file
    FILE* fptr = fopen(filename, "r");

    // check if it exists
    if (fptr == NULL) {
        fprintf(stderr, "a7: %s: %s\n", filename, strerror(errno));
        return NULL;
    }

    // alloc init arr
    size_t capacity = 100;
    size_t size = 0;
    data = malloc(capacity);

    // check malloc succeeded
    if (data == NULL) {
        fprintf(stderr, "a7: malloc: %s\n", strerror(errno));
        goto fail;
    }

    // write into dynamic arr
    while (fgets(data + size, capacity - size, fptr) != NULL) {
        size += strlen(data + size);

        // double capacity if full
        if (size == capacity - 1) {
            char* temp = realloc(data, capacity * 2);

            // realloc failed
            if (temp == NULL) {
                fprintf(stderr, "a7: realloc: %s\n", strerror(errno));
                goto fail;
            }

            // realloc and double capacity on size limit
            data = temp;
            capacity *= 2;
        }
    }

    // check for read errors
    if (ferror(fptr)) {
        fprintf(stderr, "a7: %s: %s\n", filename, strerror(errno));
        goto fail;
    }

    // append null terminator
    data[size] = '\0';
    fclose(fptr);
    return data;

    // if something goes wrong ret NULL
    fail:
        free(data);
        fclose(fptr);
        return NULL;
}

int main(int argc, char* argv[]) {

    // no input file
    if (argc <= 1) {
        fprintf(stderr, "a7: Must specify .a7 files to run\n");
        return 64;
    }

    // read file
    char* data = read_file(argv[1]);

    // NULL check
    if (data == NULL) {
        return 74;
    }

    // init a lexer
    Lexer lx;
    lexer_init(&lx, data);
    Token next;

    // printing tokens loop
    do {
        next = next_token(&lx);
        print_token(&next);
    } while (next.token_type != TOK_EOF);


    free(data);
    return 0;
}
