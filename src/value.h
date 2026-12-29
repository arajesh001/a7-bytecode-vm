#ifndef VALUE_H
#define VALUE_H

#include <stdbool.h>


typedef enum {
    VAL_NUM,
    VAL_BOOL,
    VAL_NIL
} ValueKind;

typedef struct Value {
    ValueKind kind;
    union {
        bool boolean;
        double number;
    } as;
} Value;


Value make_number_value(double number);

Value make_boolean_value(bool boolean);

Value make_nil_value(void);

// CALLER has to print \n
void print_value(Value value);

// nil, false, 0
bool is_falsy(Value value);

// diff kinds; nvr eq (0 == false --> false)
bool values_equal(Value a, Value b);

#endif
