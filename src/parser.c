#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "lexer.h"

// MAIN LOGIC
// expression -> term
// term -> factor ( ( "+" | "-" ) factor )*
// factor -> unary ( ( "*" | "/" ) unary )*
// unary -> ( "-" | "!" ) unary | primary
// primary -> NUM | "true" | "false" | "nil" | "(" expression ")"



typedef struct {
    Lexer lexer;
    Token cur;
    Token prev;
    bool err_flag;
} Parser;
