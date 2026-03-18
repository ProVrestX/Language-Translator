#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

#define MAX_BYTE 256
#define MAX_WORD 65536
#define MAX_DWORD 4294967296

typedef struct {
    unsigned char* code;
    unsigned char* data;
    int code_len;
    int data_len;
} Bin_code;

typedef struct {
    unsigned char* data;
    int size;
    int capacity;
} Buffer;

typedef enum {
    NTYPE = 0,
    NUM = 1,
    OP = 2,
    MARK = 3,
    REG = 4,
    OTHER = 5
} Type_node;

typedef struct {
    int id;
    int addr;
} Mark;

typedef struct Def_table {
    Mark *mark;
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

typedef enum {
    NDEF = 0,
    PUSH,
    POP,
    MOV,
    ADD,
    SUB,
    MUL,
    DIV,
    IMUL,
    XOR,
    INC,
    DEC,
    SHL,
    SHR,
    CMP,
    JMP,
    OP_SQ_BR,
    CL_SQ_BR,
    SYSCALL,
    DQ
} Op_type;

typedef enum {
    JMP_UNC = 0,
    JE = 4,
    JNE = 5,
    JL = 0xC,
    JGE = 0xD,
    JLE = 0xE,
    JG = 0xF
} Jmp_type;

typedef enum {
    SECTION_TEXT = 0,
    SECTION_DATA,
    GLOBAL,
    EXTERN,
    QWORD,
    END
} Other_type;

#endif