#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include "types.h"

Node_t* parser(Token *token);
char* get_text_from_file(const char *name_file);

#define GET_FUNC(case_if, op) \
    case case_if: \
        pos++; \
\
        if(token->type[pos] == OP && token->data[pos] == OP_BR) { \
            pos++; \
            Node_t *val = op(get_E()); \
\
            if(token->type[pos] != OP || token->data[pos] != CL_BR) \
                end_prog(node, "Err get_F\n"); \
            pos++; \
\
            return val; \
        } \
\
        break;
    
#define CHECK_DATA(chk_data, str) \
    if(token->data[pos] != chk_data) { \
        fprintf(stderr, "%s\n",str); \
        return NULL; \
    }

#endif 