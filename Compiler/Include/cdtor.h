#ifndef CDTOR_H
#define CDTOR_H

#include "types.h"

Node_t *create_node(Type_node type, int data, Node_t *left, Node_t *right);
void destructor_tree(Node_t *node);
Token *create_token(int size);
void destructor_token(Token *token);
Node_t *copy_node(Node_t *node);

#endif /* CDTPOR_H */
