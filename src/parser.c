#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "lexer.h"


typedef struct {
    Lexer lexer;
    Token cur;
    Token prev;
    bool err_flag;
} Parser;
