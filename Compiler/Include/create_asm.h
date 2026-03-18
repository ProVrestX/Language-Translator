#ifndef CREATE_ASM_H
#define CREATE_ASM_H

#include "stdio.h"
#include "types.h"

void create_asm_file(Node_t *node, Token *token, const char *name_file);

#define WRITE_OP(case_if, op) \
    case case_if: \
        write_code_element(node->L, token, file); \
        write_code_element(node->R, token, file); \
        fprintf(file, "\tpop r12\n" "\tpop r11\n" "\t%s r11, r12\n" "\tpush r11\n", op); \
        break;

#endif