#include "vm.h"
#include "chunk.h"
#include "value.h"
#include <stdio.h>
#include <assert.h>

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

static bool push(Vm* vm, Value val) {
    if (vm->sp == STACK_SIZE) {
        runtime_err(vm->chunk->lines[vm->ip-1], "stack overflow");
        return false;
    }
    vm->stack[vm->sp] = val;
    vm->sp++;
    return true;
}

static Value pop(Vm* vm) {
    assert(vm->sp > 0);
    Value val = vm->stack[vm->sp-1];
    vm->sp--;
    return val;
}

static uint8_t read_byte(Vm* vm) {
    uint8_t cur = vm->chunk->code[vm->ip];
    vm->ip++;
    return cur;
}

bool run(const Chunk* chunk) {
    Vm vm = {0};
    vm.chunk = chunk;

    // only ret --> end loop
    while (true) {
        OpCode op = read_byte(&vm);

        switch (op) {
            // PHASE 1
            case OP_CONST: {
                uint8_t idx = read_byte(&vm);
                bool ok = push(&vm, vm.chunk->constants[idx]);
                if (!ok) {return false;}
                break;
            }
            case OP_RETURN:
                print_value(pop(&vm));
                printf("\n");
                return true;
            // LATER
            case OP_NEG:
            case OP_ADD:
            case OP_SUB:
            case OP_MUL:
            case OP_DIV:
                runtime_err(chunk->lines[vm.ip - 1], "operator not implemented yet");
                return false;
        }
    }
}
