#include <stdio.h>
#include <stdlib.h>

#include "types.h"
#include "graph_dump.h"
#include "tools.h"

static void get_global_settings(char **str);
static void get_element_settings(char **str);
static void insert_elements(FILE *file, Node_t *node, Token *token, char *settings, int rank, char position, int num_pos);

void graph_dump(Node_t *node, Token *token, char *name_file) {

    FILE *graph_file = fopen(name_file, "w");

    char *graph_settings = NULL;
    char *graph_element_settings = NULL;

    get_global_settings(&graph_settings);
    get_element_settings(&graph_element_settings); 

    fprintf(graph_file, graph_settings);

    insert_elements(graph_file, node, token, graph_element_settings, 1, 'S', 1);

    fprintf(graph_file, "}\n");

    fclose(graph_file);
    free(graph_settings);
    free(graph_element_settings);
}

void get_global_settings(char **str) {

    FILE *file = fopen("files/graph_settings.txt", "r");

    int length_file = get_length_file(file);

    *str = (char*)calloc(length_file + 1, sizeof(char));
    (*str)[length_file] = 0;

    fread(*str, sizeof(char), length_file, file);

    fclose(file);
    return;
}

void get_element_settings(char **str) {

    FILE *file = fopen("files/graph_element_settings.txt", "r");

    int length_file = get_length_file(file);

    *str = (char*)calloc(length_file + 1, sizeof(char));
    (*str)[length_file] = 0;

    fread(*str, sizeof(char), length_file, file);

    fclose(file);
    return;
}

void insert_elements(FILE *file, Node_t *node, Token *token, char *settings, int rank, char position, int id) {
  
    if(node == NULL) return;

    // printf("node: %d, %d, %p, %p\trank: %d\n", node->type, node->data, node->left, node->right, rank);

    // while(node->data[0] == ' ') node->data++;
    fprintf(file, "\telem_%d%c_%d ", rank, position, id);
    char *val = (char*)calloc(10, sizeof(char)); 
    
    switch (node->type) {

        case NUM: 
            sprintf(val, "%d", node->data);
            fprintf(file, settings, "NUM", val, rank);
            break;

        case OP: {
            const int cnt_negat = 2;
            const int cnt_op = 22 + cnt_negat;
            char op_list[cnt_op][8] = {";", "$", "ndef", "add", "sub", "mul", "div", "pow", "sqrt", "sin", "cos", "(", ")", "{", "}", "==", "=", "+=", "-=", "*=", "/=", "if", "while", "print"};

            sprintf(val, "%s", op_list[node->data + cnt_negat]);
            fprintf(file, settings, "OP", val, rank);
            break;
        }

        case VAR:
            sprintf(val, "%s", token->def_table.name[node->data]);
            fprintf(file, settings, "VAR", val, rank);
            break;

    }

    free(val);

    if(node->left != NULL) {
        // printf("go left\n");
        int idL = (id << 1) + 0;
        insert_elements(file, node->left, token, settings, rank + 1, 'L', idL);
        fprintf(file, "\telem_%d%c_%d -> elem_%d%c_%d [label = \"L\"];\n", rank, position, id, rank + 1, 'L', idL);
    }

    if(node->right != NULL) {
        // printf("go right\n");
        int idR = (id << 1) + 1;
        insert_elements(file, node->right, token, settings, rank + 1, 'R', idR);
        fprintf(file, "\telem_%d%c_%d -> elem_%d%c_%d [label = \"R\"];\n", rank, position, id, rank + 1, 'R', idR);
    }

    // printf("Ret\n");
    return;
}



