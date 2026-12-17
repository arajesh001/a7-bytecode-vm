#include "lexer.h"
#include "token.h"
#include <stdbool.h>
#include <string.h>

// key word lookup table and struct
typedef struct {
    const char* text;
    TokenType type;
} Keyword;

static const Keyword keywords[] = {
    { "local", TOK_LOCAL },
    { "fn", TOK_FN },
    { "return", TOK_RETURN },
    { "if", TOK_IF },
    { "else", TOK_ELSE },
    { "while", TOK_WHILE },
    { "for", TOK_FOR },
    { "in", TOK_IN },
    { "break", TOK_BREAK },
    { "true", TOK_TRUE },
    { "false", TOK_FALSE },
    { "nil", TOK_NIL }
};

void lexer_init(Lexer* lx, const char* buf) {
    lx->current = buf;
    lx->start = buf;
    lx->line_num = 1;
}

// token helper fn
static Token make_token(Lexer* lx, TokenType type) {
    Token tok;
    tok.token_type = type;
    tok.start = lx->start;
    tok.length = lx->current - lx->start;
    tok.line_num = lx->line_num;
    return tok;
}

// strip fn
static void skip_whitespace(Lexer* lx) {
    // skip space, tab, carriage ret
    while (true) {
        switch (*lx->current) {
            case ' ':
            case '\t':
            case '\r':
                lx->current++;
                continue;
            case '\n':
                lx->line_num++;
                lx->current++;
                continue;
            // COMMENTS CASE!
            case '/':
                if (*(lx->current+1) == '/') {
                    lx->current += 2;
                    while (*lx->current != '\n' && *lx->current != '\0') {
                        lx->current++;
                    }
                    continue;
                }
                break;
        }
        break;
    }
}

// helper for comparisons
static bool match(Lexer* lx, char expected) {
    if (*lx->current == expected) {
        lx->current++;
        return true;
    }
    return false;
}

static bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

static bool is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static Token lex_name(Lexer* lx) {
    while(is_alpha(*lx->current) || is_digit(*lx->current)) {
        lx->current++;
    }
    size_t length = lx->current - lx->start;
    for (size_t i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
        // check matches any keywords w/len & cmp
        if (length == strlen(keywords[i].text) && (memcmp(lx->start, keywords[i].text, length) == 0)) {
            return make_token(lx, keywords[i].type);
        }
    }
    return make_token(lx, TOK_IDENT);
}

static Token lex_str(Lexer* lx) {
    while (*lx->current != '"') {
        if (*lx->current == '\0') {return make_token(lx, TOK_ERR);}
        lx->current++;
    }
    // skip closing "
    lx->current++;
    return make_token(lx, TOK_STR);
}

Token next_token(Lexer* lx) {

    // skip w helper
    skip_whitespace(lx);

    // mark start
    lx->start = lx->current;

    // END of str check
    if (*lx->current == '\0') {
        return make_token(lx, TOK_EOF);
    }

    // save & inc
    char c = *lx->current;
    lx->current++;


    // nums
    if (is_digit(c)) {
        // regular loop
        while (is_digit(*lx->current)) {
            lx->current++;
        }

        // decimal pt
        if (*lx->current == '.' && is_digit(*(lx->current + 1))) {
            lx->current++;

            // loop decimals
            while (is_digit(*lx->current)) {
                lx->current++;
            }
        }
        return make_token(lx, TOK_NUM);
    }

    // names & keywords
    if(is_alpha(c)) {return lex_name(lx);}

    // strings
    if(c == '"') {return lex_str(lx);}

    // basic cases
    switch (c) {
        case '(':
            return make_token(lx, TOK_OPEN_PAREN);
        case ')':
            return make_token(lx, TOK_CLOSE_PAREN);
        case '{':
            return make_token(lx, TOK_OPEN_BRACE);
        case '}':
            return make_token(lx, TOK_CLOSE_BRACE);
        case '[':
            return make_token(lx, TOK_OPEN_BRACKET);
        case ']':
            return make_token(lx, TOK_CLOSE_BRACKET);
        case ',':
            return make_token(lx, TOK_COMMA);
        case ';':
            return make_token(lx, TOK_SEMICOLON);
        case ':':
            return make_token(lx, TOK_COLON);
        case '+':
            return make_token(lx, TOK_PLUS);
        case '-':
            return make_token(lx, TOK_MINUS);
        case '*':
            return make_token(lx, TOK_STAR);
        case '/':
            return make_token(lx, TOK_SLASH);
        case '=':
            return match(lx, '=') ? make_token(lx, TOK_EQUAL_EQUAL) : make_token(lx, TOK_EQUAL);
        case '!':
            return match(lx, '=') ? make_token(lx, TOK_BANG_EQUAL) : make_token(lx, TOK_BANG);
        case '<':
            return match(lx, '=') ? make_token(lx, TOK_LESS_EQUAL) : make_token(lx, TOK_LESS);
        case '>':
            return match(lx, '=') ? make_token(lx, TOK_GREATER_EQUAL) : make_token(lx, TOK_GREATER);

        // SINGLE & and | NOT ALLOWED IN A7 --> ret err tok
        case '&':
            return match(lx, '&') ? make_token(lx, TOK_AND_AND) : make_token(lx, TOK_ERR);
        case '|':
            return match(lx, '|') ? make_token(lx, TOK_OR_OR) : make_token(lx, TOK_ERR);
    }

    // err if no match
    return make_token(lx, TOK_ERR);
}
