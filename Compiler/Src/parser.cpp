#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "types.h"
#include "defines.h"
#include "tools.h"
#include "cdtor.h"
#include "parser.h"

static Node_t *get_G();

static Node_t *get_E();
static Node_t *get_T();
static Node_t *get_Pow();
static Node_t *get_P();
static Node_t *get_N();
static Node_t *get_V();
static Node_t *get_F();

static Node_t *get_OP();
static Node_t *get_IF();
static Node_t *get_WHILE();
static Node_t *get_PRINT();
static Node_t *get_A();

static Node_t *node;
static Token *token;
static int pos = 0;

Node_t* parser (Token *token_in) {

    token = token_in;

    node = get_G();

    if(node == NULL)
        end_prog(node, "Err parser\n");
    
    return node;
}

Node_t *get_G() {

    Node_t *val = get_OP();

    if(token->type[pos] != OP || token->data[pos] != END) {
        destructor_tree(val);
        end_prog(node, "Err get_G\n");
    }

    pos++;

    return val;
}

Node_t *get_E(){
    
    Node_t *val = get_T();

    while(token->type[pos] == OP && (token->data[pos] == ADD || token->data[pos] == SUB)) {

        int op = token->data[pos];
        pos++;

        Node_t *val2 = get_T();

        if(op == ADD)
            val = _ADD(val, val2);
        else
            val = _SUB(val, val2);
    }

    return val;
}

Node_t *get_T(){

    Node_t *val = get_Pow();

    while(token->type[pos] == OP && (token->data[pos] == MUL || token->data[pos] == DIV)) {

        int op = token->data[pos];
        pos++;

        Node_t *val2 = get_Pow();
        
        if(op == MUL)
            val = _MUL(val, val2);
        else
            val = _DIV(val, val2);
    }

    return val;
}

Node_t *get_Pow() {

    Node_t *val = get_P();

    while(token->type[pos] == OP && token->data[pos] == POW) {
        pos++;

        Node_t *val2 = get_P();
        
        val = _POW(val, val2);
    }

    return val;
}

Node_t *get_P() {

    if(token->type[pos] == NUM)
        return get_N();

    if(token->type[pos] == VAR)
        return get_V();

    if(token->data[pos] == OP_BR) {
        pos++;

        Node_t *val = get_E();

        if(token->data[pos] != CL_BR)
            end_prog(node, "Err get_P\n"); 
        pos++;

        return val;
    }

    return get_F();
}

Node_t *get_N(){
    
    if(token->type[pos] == NUM) {
        return _NUM(token->data[pos++]);
    }
    
    return NULL;
}

Node_t *get_V(){

    if(token->type[pos] == VAR) {

        return _VAR(token->data[pos++]);
    }

    return NULL;
}

Node_t *get_F(){

    if(token->type[pos] == OP) {

        switch(token->data[pos]) {
            GET_FUNC(SQRT, _SQRT);
            GET_FUNC(SIN, _SIN);
            GET_FUNC(COS, _COS);
        } 
    }

    return NULL;
}

Node_t *get_OP() {
    while(token->type[pos] == OP && token->data[pos] == END_STR) {
        pos++;
    }

    Node_t *head_node = _END_STR(NULL, NULL);
    Node_t *val = head_node;
    Node_t *val2 = NULL;
    int need_end_str = 0;

    while(token->data[pos] != CL_CBR && token->data[pos] != END) {

        switch(token->data[pos]) {

            case IF:
                pos++;
                val->L = get_IF();
                break;
                
            case WHILE:
                pos++;
                val->L = get_WHILE();
                break;
            
            case PRINT:
                pos++;
                val->L = get_PRINT();
                break;
            
            case TEST:
                pos++;
                val->L = create_node(OP, TEST, NULL, NULL);
                break;

            case OP_CBR:
                pos++;
                val->L = get_OP();
                break;

            default:
                need_end_str = 1;
                val->L = get_A();
                break;
        }

        printf("pos: %d\n", pos);
        while(need_end_str || (token->type[pos] == OP && token->data[pos] == END_STR)) {
            CHECK_DATA(END_STR, "Not ;");
            pos++;
            need_end_str = 0;
        }
        
        if(token->data[pos] == CL_CBR || token->data[pos] == END) {
            replace_node(val, val->L);
            break;
        }

        val2 = _END_STR(NULL, NULL);
        val->R = val2;
        val = val2;

    }

    return head_node;
}

Node_t *get_IF() {
    if(token->type[pos] != OP) {
        fprintf(stderr, "Get_IF get non operation\n");
        return NULL;
    }

    Node_t *val = _IF(NULL, NULL);

    CHECK_DATA(OP_BR, "Get_IF not get (");
    pos++;
    val->L = get_E();
    CHECK_DATA(CL_BR, "Get_IF not get )");
    pos++;

    CHECK_DATA(OP_CBR, "Get_IF not get {");
    pos++;
    val->R = get_OP();
    CHECK_DATA(CL_CBR, "Get_IF not get }");
    pos++;

    return val;
}

Node_t *get_WHILE() {
    if(token->type[pos] != OP) {
        fprintf(stderr, "Get_WHILE get non operation\n");
        return NULL;
    }

    Node_t *val = _WHILE(NULL, NULL);

    CHECK_DATA(OP_BR, "Get_WHILE not get (");
    pos++;
    val->L = get_E();
    CHECK_DATA(CL_BR, "Get_WHILE not get )");
    pos++;

    CHECK_DATA(OP_CBR, "Get_WHILE not get {");
    pos++;
    val->R = get_OP();
    CHECK_DATA(CL_CBR, "Get_WHILE not get }");
    pos++;

    return val;
}

Node_t *get_PRINT() {
    if(token->type[pos] != OP) {
        fprintf(stderr, "get_PRINT get non operation\n");
        return NULL;
    }

    Node_t *val = _PRINT(NULL);

    CHECK_DATA(OP_BR, "get_PRINT not get (");
    pos++;
    val->L = get_E();
    CHECK_DATA(CL_BR, "get_PRINT not get )");
    pos++;

    return val;
}

Node_t *get_A() {

    if(token->type[pos] != VAR) {
        fprintf(stderr, "Get_A get non var\n");
        return NULL;
    }

    Node_t *val = _ASSIGN(ASSIGN, NULL, NULL);

    val->L = get_V();
    int op_data = token->data[pos];
    pos++;

    if(op_data != ASSIGN) {
        val->R = create_node(OP, op_data - ADD_EQ + ADD, copy_node(val->L), NULL);
        val->R->R = get_E();
    }
    else {
        val->R = get_E();
    }

    return val;
}

char *get_text_from_file(const char *name_file) {
    if(name_file == NULL) return NULL;

    FILE *file = fopen(name_file, "r");

    int length_file = get_length_file(file);

    char *text_in = (char*)calloc(length_file + 1, sizeof(char));
    char *text_out = (char*)calloc(length_file + 1, sizeof(char));
    text_out[length_file] = 0;

    fread(text_in, sizeof(char), length_file, file);

    int cnt_symbols = 0;
    int is_word = 0;
    int need_space = 0;

    for(int pos = 0; pos < length_file; pos++) {

        if(text_in[pos] != ' ' && text_in[pos] != '\n' && text_in[pos] != '\r') {
            
            if(isalpha(text_in[pos]) || text_in[pos] == '_') {
                if(is_word == 0 && need_space == 1) text_out[cnt_symbols++] = ' ';
                is_word = 1;
                need_space = 1;
            }

            else {
                is_word = 0;
                need_space = 0;
            }

            text_out[cnt_symbols++] = text_in[pos];

        }

        else {
            is_word = 0;
        }
    }
    text_out[cnt_symbols] = 0;

    fclose(file);
    free(text_in);
    return text_out;
}
