#include <stdio.h>
#include <stdlib.h>

#include "types.h"
#include "defines.h"
#include "cdtor.h"

Node_t *create_node(Type_node type, int data, Node_t *left, Node_t *right) {

    Node_t* node = (Node_t*)malloc(sizeof(Node_t));
    *node = {type, data, left, right};

    return node;
}

void destructor_tree(Node_t *node) {
    if(node == NULL) return;

    destructor_tree(node->left);
    destructor_tree(node->right);

    free(node);
}

Token *create_token(int size) {
    Token *token = (Token*)calloc(1, sizeof(Token));
    token->size = 0;

    token->def_table.size = size;
    token->def_table.cnt = 0;
    token->def_table.id = (int*)calloc(token->def_table.size, sizeof(int));
    token->def_table.name = (char**)calloc(token->def_table.size, sizeof(char*));

    return token;
}

void destructor_token(Token *token) {
    if(token == NULL) return;

    if(token->data) free(token->data);
    if(token->type) free(token->type);
    token->size = 0;

    
    for(int i = 0; i < token->def_table.cnt; i++)
        if(token->def_table.name[i]) free(token->def_table.name[i]);

    if(token->def_table.id) free(token->def_table.id);
    if(token->def_table.name) free(token->def_table.name);
    token->def_table.cnt = 0;
    token->def_table.size = 0;

    free(token);

    return;
}

Node_t *copy_node(Node_t *node) {
    if(node == NULL) return NULL;

    Node_t *new_node = _NUM(node->data);

    new_node->type = node->type;
    new_node->left = copy_node(node->left);
    new_node->right = copy_node(node->right);

    return new_node;
}