#include "value.h"
#include <stdio.h>

Value make_number_value(double number) {
    Value new = {0};
    new.kind = VAL_NUM;
    new.as.number = number;
    return new;
}

Value make_boolean_value(bool boolean) {
    Value new = {0};
    new.kind = VAL_BOOL;
    new.as.boolean = boolean;
    return new;
}

Value make_nil_value(void) {
    Value new = {0};
    new.kind = VAL_NIL;
    return new;
}

void print_value(Value value) {
    switch (value.kind) {
        case VAL_NUM:
            printf("%.14g", value.as.number);
            break;
        case VAL_BOOL:
            printf("%s", value.as.boolean ? "true" : "false");
            break;
        case VAL_NIL:
            printf("nil");
            break;
    }
}

bool is_falsy(Value value) {
    switch (value.kind) {
        case VAL_NUM:
            return value.as.number == 0;
        case VAL_BOOL:
            return !value.as.boolean;
        case VAL_NIL:
            return true;
    }
    return false;
}

bool values_equal(Value a, Value b) {
    if (a.kind != b.kind) {
        return false;
    }

    // same kind from here
    switch (a.kind) {
        case VAL_NUM:
            return a.as.number == b.as.number;
        case VAL_BOOL:
            return a.as.boolean == b.as.boolean;
        case VAL_NIL:
            return true;
    }
    return false;
}
