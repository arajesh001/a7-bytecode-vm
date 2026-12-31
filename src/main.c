#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>
#include "lexer.h"
#include "token.h"
#include "ast.h"
#include "parser.h"
#include "chunk.h"
#include "compiler.h"
#include "vm.h"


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

static void token_mode(const char* data) {
    // init a lexer
    Lexer lx;
    lexer_init(&lx, data);
    Token next;

    // printing tokens loop
    do {
        next = next_token(&lx);
        print_token(&next);
    } while (next.token_type != TOK_EOF);
}

// rets exit code: 0 = ok, 65 = syntax error
static int ast_mode(const char* data) {
    /*
    // TEMP --> TIL parser is implemented
    (void)data;

    // hand-built test trees (TEMP)
    // 1 + 2 * 3  -->  (+ 1 (* 2 3))
    Node* a = make_binary_node(1, TOK_PLUS,
        make_number_node(1, 1),
        make_binary_node(1, TOK_STAR, make_number_node(1, 2), make_number_node(1, 3)));

    // (1 - 2) - 3  -->  (- (- 1 2) 3)
    Node* b = make_binary_node(1, TOK_MINUS,
        make_binary_node(1, TOK_MINUS, make_number_node(1, 1), make_number_node(1, 2)),
        make_number_node(1, 3));

    // WITH UNARY
    // -(1 + 2) * 3  -->  (* (- (+ 1 2)) 3)
    Node* c = make_binary_node(1, TOK_STAR,
        make_unary_node(1, TOK_MINUS,
            make_binary_node(1, TOK_PLUS, make_number_node(1, 1), make_number_node(1, 2))),
        make_number_node(1, 3));

    // WITH LITERALS
    // !true + nil  -->  (+ (! true) nil)
    Node* d = make_binary_node(1, TOK_PLUS,
        make_unary_node(1, TOK_BANG, make_bool_node(1, true)),
        make_nil_node(1));

    print_node(a);
    printf("\n");
    print_node(b);
    printf("\n");
    print_node(c);
    printf("\n");
    print_node(d);
    printf("\n");

    free_node(a);
    free_node(b);
    free_node(c);
    free_node(d);
    */

    Node* tree = parse(data);

    // parse alr printed err
    if (tree == NULL) {
        return 65;
    }

    // tree is a block holding the whole program --> one stmt per line
    for (size_t i = 0; i < tree->as.block.stmts.count; i++) {
        print_node(tree->as.block.stmts.arr[i]);
        printf("\n");
    }
    free_node(tree);
    return 0;
}

// rets exit code: 0 = ok, 65 = syntax error
static int bytecode_mode(const char* data) {
    Node* tree = parse(data);

    // parse alr printed err
    if (tree == NULL) {
        return 65;
    }

    Chunk chunk = {0};
    bool ok = compile(tree, &chunk);

    // chunk doesnt point into tree
    free_node(tree);

    if (ok) {
        print_chunk(&chunk);
    }
    free_chunk(&chunk);
    return ok ? 0 : 65;
}

// rets exit code: 0 = ok, 65 = syntax error, 70 = runtime error
static int run_mode(const char* data) {
    Node* tree = parse(data);

    // parse alr printed err
    if (tree == NULL) {
        return 65;
    }

    Chunk chunk = {0};
    bool compiled = compile(tree, &chunk);

    // chunk doesnt point into tree
    free_node(tree);

    // compile alr printed err
    if (!compiled) {
        free_chunk(&chunk);
        return 65;
    }

    bool ok = run(&chunk);
    free_chunk(&chunk);
    return ok ? 0 : 70;
}


int main(int argc, char* argv[]) {
    // no input file OR flags
    // multiple flags NOT allowed (rn)
    if (argc != 3) {
        fprintf(stderr, "usage: a7 --tokens|--ast|--bytecode|--run file.a7\n");
        return 64;
    }

    // flags check
    bool is_tokens = strcmp(argv[1], "--tokens") == 0;
    bool is_ast = strcmp(argv[1], "--ast") == 0;
    bool is_bytecode = strcmp(argv[1], "--bytecode") == 0;
    bool is_run = strcmp(argv[1], "--run") == 0;

    // no known flag
    if (!is_tokens && !is_ast && !is_bytecode && !is_run) {
        fprintf(stderr, "a7: unknown flag: %s\n", argv[1]);
        return 64;
    }

    // read file
    char* data = read_file(argv[2]);

    // NULL check
    if (data == NULL) {
        return 74;
    }

    int exit_code = 0;

    // main flag branches
    if (is_tokens) {
        token_mode(data);
    }
    else if (is_ast) {
        // ast_mode(data);
        exit_code = ast_mode(data);
    }
    else if (is_bytecode) {
        exit_code = bytecode_mode(data);
    }
    else if (is_run) {
        exit_code = run_mode(data);
    }

    free(data);
    return exit_code;
}
