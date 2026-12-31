#include "vm.h"
#include "chunk.h"
#include "value.h"
#include <stdio.h>

#define STACK_SIZE 256

typedef struct Vm {
    const Chunk* chunk;
    // %rip and %rsp equivilent but w/idx
    // sp is next FREE slot
    size_t ip;
    size_t sp;
    Value stack[STACK_SIZE];
} Vm;

// same as compiler err w//o flag: VM stops --> first err
static void runtime_err(int line_num, const char* message) {
    fprintf(stderr, "RuntimeError: line %d: %s\n", line_num, message);
}


bool run(const Chunk* chunk) {
    // TEMP --> delete once the loop works
    runtime_err(chunk->lines[0], "vm not implemented yet");
    return false;
}
