#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// allocates a string in the heap which caller has to free
static char* read_file(const char* filename) {
    // open file
    FILE* fptr = fopen(filename, "r");

    // check if it exists
    if (fptr == NULL) {
        fprintf(stderr, "a7: %s: %s\n", filename, strerror(errno));
        exit(74);
    }

    // alloc init arr
    size_t capacity = 100;
    size_t size = 0;
    char* data = malloc(capacity);

    // check malloc succeeded
    if (data == NULL) {
        fprintf(stderr, "a7: malloc: %s\n", strerror(errno));
        fclose(fptr);
        exit(74);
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
                free(data);
                fclose(fptr);
                exit(74);
            }

            // realloc and double capacity on size limit
            data = temp;
            capacity *= 2;
        }
    }

    // check for read errors
    if (ferror(fptr)) {
        fprintf(stderr, "a7: %s: %s\n", filename, strerror(errno));
        free(data);
        fclose(fptr);
        exit(74);
    }

    // append null terminator
    data[size] = '\0';
    fclose(fptr);
    return data;
}

int main(int argc, char* argv[]) {

    // no input file
    if (argc <= 1) {
        fprintf(stderr, "a7: Must specify .a7 files to run\n");
        return 64;
    }

    // read file
    char* data = read_file(argv[1]);

    // placeholder print
    printf("%s", data);

    free(data);
    return 0;
}
