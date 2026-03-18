#include <stdio.h>
#include <stdlib.h>

#include "types.h"
#include "create_asm.h"
#include "tools.h"
#include "defines.h"

static void write_code_element(Node_t *node, Token *token, FILE *file);
static void write_print_element(Token *token, FILE *file, int id);
static void write_data_element(Token *token, FILE *file);
static int cnt_marks = 0;

void create_asm_file(Node_t *node, Token *token, const char *name_file) {

    FILE *file = fopen(name_file, "w");

    fprintf(file, "global main\n" "extern print_num\n" "section .text\n" "\n" "main:\n");

    write_code_element(node, token, file);
    
    // for(int i = 0; i < token->def_table.cnt; i++)
    //     write_print_element(token, file, i);
    fprintf(file, "\n" "\tmov rax, 0x3c\n" "\txor rdi, rdi\n" "\tsyscall\n" "\n");
    fprintf(file, "section .data\n" "\n");

    write_data_element(token, file);

    fclose(file);
}

void write_code_element(Node_t *node, Token *token, FILE *file) {

    if(node == NULL) return;

    // char *val = (char*)calloc(10, sizeof(char)); 
    
    if(node->type == NUM) {
        fprintf(file, "\tpush %d\n", node->data);
        return;
    }

    if(node->type == VAR) {
        fprintf(file, "\tpush qword [%s]\n", token->def_table.name[node->data]);
        return;
    }

    switch(node->data) {

        case END:
            return;
            break;

        case END_STR:
            write_code_element(node->L, token, file);
            write_code_element(node->R, token, file);
            break;
        
        WRITE_OP(ADD, "add");
        WRITE_OP(SUB, "sub");
        WRITE_OP(MUL, "imul");
        
        case DIV:
            write_code_element(node->L, token, file);
            write_code_element(node->R, token, file);
            fprintf(file, "\txor rdx, rdx\n" "\tpop r10\n" "\tpop rax\n" "\tdiv r10\n" "\tpush rax\n");
            break;

        case POW:
            printf("POW not ready yet (\n");
            break;

        case ASSIGN:
            write_code_element(node->R, token, file);
            fprintf(file, "\tpop qword [%s]\n", token->def_table.name[node->L->data]);
            break;
        
        case IF: {
            int num_mark = cnt_marks++;

            write_code_element(node->L, token, file);
            fprintf(file, "\tpop r10\n" "\tcmp r10, 0\n" "\tjle End_%d\n", num_mark);

            write_code_element(node->R, token, file);

            fprintf(file, "End_%d:\n", num_mark);
            break; }
        
        case WHILE: {
            int num_mark = cnt_marks++;

            fprintf(file, "Start_%d:\n", num_mark);

            write_code_element(node->L, token, file);
            fprintf(file, "\tpop r10\n" "\tcmp r10, 0\n" "\tjle End_%d\n", num_mark);

            write_code_element(node->R, token, file);

            fprintf(file, "\tjmp Start_%d\n" "End_%d:\n", num_mark, num_mark);
            break; }
        
        case PRINT:
            write_code_element(node->L, token, file);
            fprintf(file, "\tpop rsi\n" "\tcall print_num\n");
            break;
        
        case TEST:
            fprintf(file, "\tpush %d\n" "\tmov rax, 1\n" "\tmov rdi, 1\n" "\tmov rsi, rsp\n" "\tmov rdx, 1\n" "\tsyscall\n" "\tpop rsi\n", '+');
            break;

        default:
            fprintf(stderr, "ndef op <%d>\n", node->data);
            break;
        
    }
}

void write_print_element(Token *token, FILE *file, int id) {
    Def_table* table = &token->def_table;
    
    if(table->cnt < id) 
        return;

    fprintf(file, "\n" "\tmov rsi, [%s]\n" "\tcall print_num\n", table->name[id]);
}

void write_data_element(Token *token, FILE *file) {
    Def_table* table = &token->def_table;

    for(int i = 0; i < table->cnt; i++) {
        fprintf(file, "\t%s: dq 0\n", table->name[i]);
    }
}