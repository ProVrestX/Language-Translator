#ifndef TOOLS_H
#define TOOLS_H

#include <stdio.h>

void end_prog(Node_t *node, const char *err_str);
int get_len(char *str, char symbol);
int get_len_str(char *str);
int get_length_file(FILE *file);
Op_type get_op(char *op);
void increase_mass(void **mass, int new_len, int size_el);
void replace_node(Node_t *val, Node_t *val2);

#endif /* TOOLS_H */