#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stdio.h>
#include "types.h"

Token *tokenizer(char *text);

#define CHK_SYMBOL(case_if, op) \
    case case_if: \
        token->data[token->size] = op; \
        token->size++; \
        break;
    
#define CHK_MATH_SYMBOL(case_if, op) \
    case case_if: \
        token->data[token->size] = op; \
        if(text[1] == '=') { \
            token->data[token->size] += ADD_EQ - ADD; \
            text++; \
        } \
        token->size++; \
        break;

#define SKIP_TRASH \
    while (*text <= ' ' && *text) text++;

#endif 