#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>

#include "types.h"
#include "defines.h"
#include "tools.h"
#include "cdtor.h"

void end_prog(Node_t *node, const char *err_str) {
    if(node != NULL) destructor_tree(node);
    fprintf(stderr, err_str);
    exit(1);
}

int get_len(char *str, char symbol) {
    assert(str != nullptr);

    int len = 0, ip = 0;

    while(str[ip] != symbol) {
        if(str[ip] == 0) return -1;
        len++;
        ip++;
    }

    return len;
}

int get_len_str(char *str) {

    int len = 0;

    while(isalpha(str[len]) || str[len] == '_') 
        len++;

    return len;
}

int get_length_file(FILE *file) {
    assert(file != nullptr);
    
    int pos0 = ftell(file);

    fseek(file, 0, SEEK_END);
    int length_file = ftell(file);
    fseek(file, pos0, SEEK_SET);

    return length_file;
}

Op_type get_op(char *op) {
    assert(op != nullptr);

    const int cnt_op = 9;
    char op_list[cnt_op][8] = {"ndef", "add", "sub", "mul", "div", "pow", "sqrt", "sin", "cos"};

    for(int i = 0; i < cnt_op; i++) {
        if(strcmp(op, op_list[i]) == 0) return (Op_type)i;
    }

    return NDEF;
}

void increase_mass(void **mass, int new_len, int size_el) {
    *mass = realloc(*mass, size_el * new_len);
    return;
}

void replace_node(Node_t *val, Node_t *val2) {
    
    val2 = val->L;

    val->type = val2->type;
    val->data = val2->data;
    val->L = val2->L;
    val->R = val2->R;

    free(val2);
}