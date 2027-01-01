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

// pops 2 operands, false = one isnt num (alr printed)
static bool pop_numbers(Vm* vm, double* left, double* right) {
    // right was pushed last --> comes off first
    Value r = pop(vm);
    Value l = pop(vm);
    if (l.kind != VAL_NUM || r.kind != VAL_NUM) {
        runtime_err(vm->chunk->lines[vm->ip-1], "operands must be numbers");
        return false;
    }
    *left = l.as.number;
    *right = r.as.number;
    return true;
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
            case OP_RETURN: {
                return true;
            }
            case OP_GET_LOCAL: {
                uint8_t idx = read_byte(&vm);
                bool ok = push(&vm, vm.stack[idx]);
                if (!ok) {return false;}
                break;
            }
            case OP_SET_LOCAL: {
                uint8_t idx = read_byte(&vm);
                Value ans = pop(&vm);
                vm.stack[idx] = ans;
                break;
            }
            case OP_PRINT: {
                print_value(pop(&vm));
                printf("\n");
                break;
            }
            case OP_POP: {
                pop(&vm);
                break;
            }
            // LATER
            case OP_NEG: {
                Value targ = pop(&vm);
                if (targ.kind != VAL_NUM) {
                    runtime_err(vm.chunk->lines[vm.ip-1], "operand must be a number");
                    return false;
                }
                targ.as.number *= -1;
                bool ok = push(&vm, targ);
                if (!ok) {return false;}
                break;
            }
            case OP_ADD: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (!push(&vm, make_number_value(left + right))) {return false;}
                break;
            }
            case OP_SUB: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (!push(&vm, make_number_value(left - right))) {return false;}
                break;
            }
            case OP_MUL: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (!push(&vm, make_number_value(left * right))) {return false;}
                break;
            }
            case OP_DIV: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (right == 0) {
                    runtime_err(vm.chunk->lines[vm.ip-1], "division by zero");
                    return false;
                }
                if (!push(&vm, make_number_value(left / right))) {return false;}
                break;
            }
            case OP_TRUE: {
                if (!push(&vm, make_boolean_value(true))) {return false;}
                break;
            }
            case OP_FALSE: {
                if (!push(&vm, make_boolean_value(false))) {return false;}
                break;
            }
            case OP_NIL: {
                if (!push(&vm, make_nil_value())) {return false;}
                break;
            }
            case OP_NOT: {
                Value ans = pop(&vm);
                if (is_falsy(ans)) {
                    if (!push(&vm, make_boolean_value(true))) {return false;}
                }
                else {
                    if (!push(&vm, make_boolean_value(false))) {return false;}
                }
                break;
            }
            case OP_EQ: {
                Value l, r;
                r = pop(&vm);
                l = pop(&vm);
                if (!push(&vm, make_boolean_value(values_equal(r, l)))) {return false;}
                break;
            }
            case OP_LT: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (!push(&vm, make_boolean_value(left < right))) {return false;}
                break;
            }
            case OP_GT: {
                double left, right;
                if (!pop_numbers(&vm, &left, &right)) {return false;}
                if (!push(&vm, make_boolean_value(left > right))) {return false;}
                break;
            }
        }
    }
}
