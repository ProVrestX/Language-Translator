#ifndef TYPES_H
#define TYPES_H

typedef enum {
    NO_ERR        = 0,
    INPUT_IS_NULL = 1,
    ALLOC_ERR     = 2,
} Func_state;

typedef enum {
    NTYPE = 0,
    NUM   = 1,
    OP    = 2,
    VAR   = 3,
} Type_node;


typedef struct Def_table {
    int *id;
    char **name;
    int size;
    int cnt;
} Def_table;

typedef struct Token {
    Type_node* type;
    int* data;
    int size;
    Def_table def_table;
} Token;

typedef struct Node_t {
    Type_node type;
    int data;

    Node_t *left;
    Node_t *right;
} Node_t;

typedef enum {
    NDEF = 0,
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    SQRT,
    SIN,
    COS,
    OP_BR,
    CL_BR,
    OP_CBR,
    CL_CBR,
    EQUIVAL,
    ASSIGN,
    ADD_EQ,
    SUB_EQ,
    MUL_EQ,
    DIV_EQ,
    IF,
    WHILE,
    PRINT,
    TEST,
    END = -1,
    END_STR = -2
} Op_type;

#endif /* TYPES_H */
 