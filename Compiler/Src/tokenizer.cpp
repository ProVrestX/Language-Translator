#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "types.h"
#include "defines.h"
#include "tools.h"
#include "cdtor.h"
#include "tokenizer.h"

typedef enum Def_stat{
    NEW_VAR = 0,
    DEFINED_VAR = 1
} Def_stat;

static void get_El();
static int get_N();
static int get_F();
static int get_DEF(Def_stat defined);
static int get_SYM();
static char* get_STR();

static char* text;
static Token* token;

Token* tokenizer(char* text_in) {

    token = create_token(MIN_CNT_VAR_IN_TOKEN);
    text = text_in;

    int len = get_len(text, '\0');

    token->data = (int*)calloc(len, sizeof(int));
    token->type = (Type_node*)calloc(len, sizeof(Type_node));

    while(*text != 0 && token) {
        get_El();
    }
    
    if(token) {
        token->type[token->size] = OP;
        token->data[token->size] = END;
        token->size++;
    }
    
    return token;
}

void get_El() {
    if(token == NULL || text == NULL) return;

    SKIP_TRASH; 
    printf("%s\n", text);

    if(*text == '$') {
        text++;
        token->type[token->size] = OP;
        token->data[token->size] = END;
        token->size++;
    }

    else if(isdigit(*text)) {
        get_N();
    }

    else if(isalpha(*text)) {
        get_F();
    }
            
    else {
        get_SYM();
    } 

    return;   
}

int get_N() {

    token->type[token->size] = NUM;

    int val = 0;
    int pos = 0;

    for(pos; '0' <= text[pos] && text[pos] <= '9'; pos++) {
        val = val*  10 + text[pos] - '0';
    }
    
    token->data[token->size] = val;
    token->size++;

    text += pos;
    return pos;
}

int get_F() {

    const int cnt_func = 12;
    char func_name[cnt_func][8] = {"if", "while", "printf", "add", "sub", "mul", "div", "pow", "sqrt", "sin", "cos", "test"};
    Op_type func_type[cnt_func] = {IF, WHILE, PRINT, ADD, SUB, MUL, DIV, POW, SQRT, SIN, COS, TEST};

    int len = get_len_str(text);

    if(strncmp(text, "var ", 4) == 0) {
        text += 4;
        return get_DEF(NEW_VAR);
    }

    else {
        for(int pos = 0; pos < cnt_func; pos++) {

            if(len == get_len(func_name[pos], '\0') && strncmp(text, func_name[pos], len) == 0) {

                token->type[token->size] = OP;
                token->data[token->size] = func_type[pos];
                token->size++;

                text += len;
                return len;
            }
        }
    }

    get_DEF(DEFINED_VAR);
    return len;
}

// int get_DEF(int defined) {

//     Def_table* table = &token->def_table;
//     int id = 0;

//     SKIP_TRASH;
//     int len = get_len_str(text);
    
//     for(int i = 0; i < table->cnt; i++) {

//         if(strncmp(text, table->name[i], len) == 0)
//             id = table->id[i];
//     }

//     if(id == 0) {
//         if(defined == 1) {
//             fprintf(stderr, "Var not defined\n");
//             return 0;
//         }

//         table->id[table->cnt] = table->cnt + 1;
//         id = table->id[table->cnt];

//         table->name[table->cnt] = get_STR();
//         table->value[table->cnt] = 0;

//         table->cnt++;
//     }

//     else if(id != 0 && defined == 0) {
//         fprintf(stderr, "Var already defined\n");
//         return 0;
//     }

//     token->type[token->size] = VAR;
//     token->data[token->size] = id;
//     token->size++;

//     if(table->cnt == table->size) {
//         table->size *= 2;
//         increase_mass((void**)(&table->id), table->size, sizeof(int));
//         increase_mass((void**)(&table->name), table->size, sizeof(char*));
//     }

//     if(defined) text += len;
//     return len;
// }

int get_DEF(Def_stat defined) {

    Def_table* table = &token->def_table;
    int id = -1;

    SKIP_TRASH;
    int len = get_len_str(text);
    
    if(defined == NEW_VAR) {
        
        table->id[table->cnt] = table->cnt;
        id = table->id[table->cnt];
        table->name[table->cnt] = get_STR();
        table->cnt++;
        
        if(table->cnt == table->size) {
            table->size *= 2;
            increase_mass((void**)(&table->id), table->size, sizeof(int));
            increase_mass((void**)(&table->name), table->size, sizeof(char*));
        }

        if(text[len] == '=') 
            defined = DEFINED_VAR;

    }

    if(defined == DEFINED_VAR) {

        if(id == -1) {
            for(int i = 0; i < table->cnt; i++) {
                if(strncmp(text, table->name[i], len) == 0 && len == get_len_str(table->name[i]))
                    id = table->id[i];
            }

            if(id == -1) {
                fprintf(stderr, "Var not defined\n");
                return 0;
            }
        }

        token->type[token->size] = VAR;
        token->data[token->size] = id;
        token->size++;
    }

    text += len;
    return len;
}

int get_SYM() {
    
    token->type[token->size] = OP;

    switch(*text) {

        CHK_SYMBOL('(', OP_BR);
        CHK_SYMBOL(')', CL_BR);
        CHK_SYMBOL('{', OP_CBR);
        CHK_SYMBOL('}', CL_CBR);
        CHK_MATH_SYMBOL('+', ADD);
        CHK_MATH_SYMBOL('-', SUB);
        CHK_MATH_SYMBOL('*', MUL);
        CHK_MATH_SYMBOL('/', DIV);
        CHK_SYMBOL('^', POW); 
        CHK_SYMBOL(';', END_STR); 

        case '=': // добавить =< => < >

            if(text[1] == '=') {
                token->data[token->size] = EQUIVAL; 
                text++;
            }

            else {
                token->data[token->size] = ASSIGN; 
            }

            token->size++; 
            break;
    }

    text++;
    return 1;
}

char* get_STR() {

    int len = get_len_str(text);
    
    char* str = (char*)malloc(len + 1);
    str[len] = 0;
        
    strncpy(str, text, len);

    // text += len;

    return str;
}