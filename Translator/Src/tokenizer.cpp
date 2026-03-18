#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "types.h"
#include "tools.h"
#include "tokenizer.h"

static void get_El();
static int get_N();
static int get_F();
static int get_MARK();
static int get_SYM();
static char* get_STR();

static char* text;
static Token* token;

Token* Tokenizer(char* text_in) {

    token = CreateToken(8);
    text = text_in;

    int len = GetStrLen(text, '\0');

    token->data = (int*)calloc(len, sizeof(int));
    token->type = (Type_node*)calloc(len, sizeof(Type_node));

    while(*text != 0 && token) {
        get_El();
    }
    
    if(token) {
        token->type[token->size] = OTHER;
        token->data[token->size] = END;
        token->size++;
    }
    
    return token;
}

Token *CreateToken(int size) {
    Token *token = (Token*)calloc(1, sizeof(Token));
    token->size = 0;

    token->def_table.size = size;
    token->def_table.cnt = 0;
    token->def_table.mark = (Mark*)calloc(token->def_table.size, sizeof(Mark));
    token->def_table.name = (char**)calloc(token->def_table.size, sizeof(char*));

    return token;
}

void DestructToken(Token *token) {
    if(token == NULL) return;

    if(token->data) free(token->data);
    if(token->type) free(token->type);
    token->size = 0;

    
    for(int i = 0; i < token->def_table.cnt; i++)
        if(token->def_table.name[i]) free(token->def_table.name[i]);

    if(token->def_table.mark) free(token->def_table.mark);
    if(token->def_table.name) free(token->def_table.name);
    token->def_table.cnt = 0;
    token->def_table.size = 0;

    free(token);
    token = NULL;

    return;
}

void get_El() {
    if(token == NULL || text == NULL) return;

    SKIP_TRASH; 
    // printf("%s\n", text);

    if(isdigit(*text)) {
        get_N();
    }

    else if(isalpha(*text) || *text == '_') {
        get_F();
    }

    else if(*text == 0) {
        return;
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
    
    if(text[0] == '0' && text[1] == 'x') {
        text += 2;

        while(true) {

            if('0' <= text[pos] && text[pos] <= '9')
                val = val * 16 + text[pos] - '0';

            else if('a' <= text[pos] && text[pos] <= 'f')
                val = val * 16 + text[pos] - 'a' + 10;

            else    
                break;

            pos++;
        }

    }

    else {
        for(pos; '0' <= text[pos] && text[pos] <= '9'; pos++) {
            val = val * 10 + text[pos] - '0';
        }
    }
    
    token->data[token->size] = val;
    token->size++;

    text += pos;
    return pos;
}

int get_F() {

    const int cnt_func = 17;
    char func_name[cnt_func][8] = {"push", "pop", "mov", "add", "sub", "mul", "div", "imul", "xor", "inc", "dec", "shl", "shr", "cmp", "syscall", "dq"};
    Op_type func_type[cnt_func] = {PUSH, POP, MOV, ADD, SUB, MUL, DIV, IMUL, XOR, INC, DEC, SHL, SHR, CMP, SYSCALL, DQ};

    int len = GetWordLen(text);

    for(int pos = 0; pos < cnt_func; pos++) {

        if(len == GetStrLen(func_name[pos], '\0') && strncmp(text, func_name[pos], len) == 0) {

            token->type[token->size] = OP;
            token->data[token->size] = func_type[pos];
            token->size++;

            text += len;
            return len;
        }
    }

    const int cnt_reg = 16;
    char reg_name[cnt_reg][8] = {"rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"};

    for(int pos = 0; pos < cnt_reg; pos++) {

        if(len == GetStrLen(reg_name[pos], '\0') && strncmp(text, reg_name[pos], len) == 0) {

            token->type[token->size] = REG;
            token->data[token->size] = pos;
            token->size++;

            text += len;
            return len;
        }
    }

    const int cnt_jmp = 7;
    char jmp_name[cnt_jmp][8] = {"jmp", "je", "jne", "jl", "jge", "jle", "jg"};
    Jmp_type jmp_type[cnt_jmp] = {JMP_UNC, JE, JNE, JL, JGE, JLE, JG};

    for(int pos = 0; pos < cnt_jmp; pos++) {

        if(len == GetStrLen(jmp_name[pos], '\0') && strncmp(text, jmp_name[pos], len) == 0) {

            token->type[token->size] = OP;
            token->data[token->size] = JMP | (jmp_type[pos] << 8);
            token->size++;

            text += len;
            return len;
        }
    }

    const int cnt_other = 4;
    char other_name[cnt_other][8] = {"section", "global", "extern", "qword"};
    Other_type other_type[cnt_other] = {SECTION_TEXT, GLOBAL, EXTERN, QWORD};

    for(int pos = 0; pos < cnt_other; pos++) {

        if(len == GetStrLen(other_name[pos], '\0') && strncmp(text, other_name[pos], len) == 0) {

            token->type[token->size] = OTHER;
            token->data[token->size] = other_type[pos];
            text += len;

            if(pos == 0) {
                SKIP_TRASH

                if(strncmp(text, ".text", 5) == 0) {
                    token->data[token->size] = SECTION_TEXT;
                }

                else if(strncmp(text, ".data", 5) == 0) {
                    token->data[token->size] = SECTION_DATA;
                }

                else {
                    DestructToken(token);
                    return 0;
                }

                text += 5;
            }

            token->size++;

            return len;
        }
    }

    get_MARK();

    return len;
}

int get_MARK() {

    Def_table* table = &token->def_table;
    int id = -1;

    SKIP_TRASH;
    int len = GetWordLen(text);
    
    for(int i = 0; i < table->cnt; i++) {
        if(strncmp(text, table->name[i], len) == 0 && len == GetWordLen(table->name[i]))
            id = table->mark[i].id;
    }
      
    if(id == -1) {
        table->mark[table->cnt].id = table->cnt;
        id = table->mark[table->cnt].id;
        table->name[table->cnt] = get_STR();
        table->cnt++;
        
        if(table->cnt == table->size) {
            table->size *= 2;
            increase_mass((void**)(&table->mark), table->size, sizeof(Mark));
            increase_mass((void**)(&table->name), table->size, sizeof(char*));
        }
    }

    token->type[token->size] = MARK;
    token->data[token->size] = id;
    token->size++;

    text += len;
    
    return len;
}

int get_SYM() {
    
    token->type[token->size] = OP;

    switch(*text) {

        // CHK_SYMBOL('[', OP_SQ_BR);
        // CHK_SYMBOL(']', CL_SQ_BR);
        SKP_SYMBOL('[')
        SKP_SYMBOL(']')
        SKP_SYMBOL(':')
        SKP_SYMBOL(',')

        default:
            DestructToken(token);
            return 0;
            break;
    }

    text++;
    return 1;
}

char* get_STR() {

    int len = GetWordLen(text);
    
    char* str = (char*)malloc(len + 1);
    str[len] = 0;
        
    strncpy(str, text, len);

    // text += len;

    return str;
}