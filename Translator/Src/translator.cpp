#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "types.h"
#include "tools.h"
#include "translator.h"

static Buffer* GetSectionCode();
static void GetOpCode(Buffer* buffer);
static void GetMark(int addr, int ofs);
static int GetSectionData();
static void FillCodeMarks(unsigned char* code);

static Token* token;
static Def_table marks;
static int pos = 0;
static int code_offset = 0x401000;
static int data_offset = 0x402000;

Bin_code* Translator(Token* token_in) {

    if(token_in == NULL) return NULL;
    token = token_in;

    Bin_code* bin_code = (Bin_code*)calloc(1, sizeof(Bin_code));
    marks.size = token->def_table.cnt;
    marks.mark = (Mark*)calloc(marks.size, sizeof(Mark));
    marks.cnt = 0;

    while(!(token->type[pos] == OTHER && token->data[pos] == SECTION_TEXT)) pos++;
    pos++;

    Buffer* code = GetSectionCode();
    bin_code->code = code->data;
    bin_code->code_len = code->size;

    bin_code->data_len = GetSectionData();
    bin_code->data = (unsigned char*)malloc(bin_code->data_len);
    memset(bin_code->data, 0, bin_code->data_len);
    // bin_code->data = data->data;
    // bin_code->data_len = data->size;

    FillCodeMarks(bin_code->code);

    free(code);
    free(marks.mark);
    // free(data);
    return bin_code;
}

Buffer* GetSectionCode() {

    Buffer* buffer = (Buffer*)calloc(1, sizeof(Buffer));
    buffer->data = (unsigned char*)calloc(64, 1);
    buffer->capacity = 64;
    buffer->size = 0;

    // unsigned char* code = buffer->data;
    // int size = 0;

    // fprintf(stderr, "Code enter pos: %d\n", pos);

    while(!(token->type[pos] == OTHER && token->data[pos] == SECTION_DATA) &&
        !(token->type[pos] == OTHER && token->data[pos] == END)) {

        // printf("Token type: %d", token->type[pos]);
        
        if(token->type[pos] == OP)
            GetOpCode(buffer);
        else if (token->type[pos] == MARK)
            GetMark(buffer->size, code_offset);
        
        if(buffer->size + 16 > buffer->capacity) {
            buffer->capacity *= 2;
            increase_mass((void**)(&buffer->data), buffer->capacity, sizeof(char));
        }
        if(marks.cnt >= marks.size) {
            marks.size *= 2;
            increase_mass((void**)(&marks.mark), marks.size, sizeof(Mark));
        }
    }

    // buffer->size = size;
    return buffer;
}

void GetOpCode(Buffer* buffer) {
    unsigned char* buf = buffer->data + buffer->size;
    int type = 0;
    int data = 0;
    int data2 = 0;
    // fprintf(stderr, "Op type: %d\n", token->data[pos] & 0xFF);
    // fprintf(stderr, "Marks cnt: %d\n", marks.cnt);

    switch(token->data[pos] & 0xFF) {

        case PUSH:
            pos++;
            type = token->type[pos];
            data = token->data[pos];

            if(type == NUM) {
                buf[0] = 0x68;
                for(int i = 1; i < 5; i++) {
                    buf[i] = data & 0xff;
                    data >>= 8;
                }
                buffer->size += 5;
            }

            else if(type == REG) {
                if(data > 8) {
                    buf[0] = 0x41;
                    buffer->size++;
                    buf++;
                }
                buf[0] = 0x50 + (data % 8);
                buffer->size++;
            }

            else if(type == OTHER && data == QWORD) { //
                buf[0] = 0xff;
                buf[1] = 0x34;
                buf[2] = 0x25;
                buffer->size += 3;
                buf += 3;
                
                ADD_MARK
            }
            
            pos++;
            break;


        case POP:
            pos++;
            type = token->type[pos];
            data = token->data[pos];

            if(type == REG) {
                if(data > 8) {
                    buf[0] = 0x41;
                    buffer->size++;
                    buf++;
                }
                buf[0] = 0x58 + (data % 8);
                buffer->size++;
            }

            else if(type == OTHER && data == QWORD) {
                buf[0] = 0x8f;
                buf[1] = 0x04;
                buf[2] = 0x25;
                buffer->size += 3;
                buf += 3;

                ADD_MARK
            }

            pos++;
            break;
        

        case MOV:
            pos++;
            type = token->type[pos];
            data = token->data[pos];
            pos++;

            if(type == REG) {
                if(token->type[pos] == NUM) {

                    if(data > 8) {
                        buf[0] = 0x41;
                        buffer->size++;
                        buf++;
                    }

                    buf[0] = 0xb8 + (data % 8);
                    buffer->size++;
                    buf++;

                    data = token->data[pos];
                    for(int i = 0; i < 4; i++) {
                        buf[i] = data & 0xff;
                        data >>= 8;
                    }

                    buffer->size += 4;
                }

                else if(token->type[pos] == REG) {

                    char rex = 0b01001000;
                    int data2 = token->data[pos];

                    if(data > 8) {
                        rex |= 1;
                    }
                    if(data2 > 8) {
                        rex |= 0b100;
                    }

                    buf[0] = rex;
                    buf[1] = 0x89;
                    buf[2] = (0xc0 + (data % 8) + (data2 % 8) * 8);
                    buffer->size += 3;
                }

                else if(token->type[pos] == MARK) {
                    
                    if(data < 8) {
                        buf[0] = 0x48;
                    }
                    else {
                        buf[0] = 0x4c;
                    }
                    
                    buf[1] = 0x8b;
                    buf[2] = 0x04 + (data % 8) * 8;
                    buf[3] = 0x25;
                    buffer->size += 4;
                    buf += 4;
                    ADD_MARK
                }

            }

            else if(type == OTHER && data == QWORD) {  // нет mem, num
                data = token->data[pos];
                pos++;
                int data2 = token->data[pos];

                if(data2 < 8) {
                    buf[0] = 0x48;
                }
                else {
                    buf[0] = 0x4c;
                }
                
                buf[1] = 0x89;
                buf[2] = 0x04 + (data2 % 8) * 8;
                buf[3] = 0x25;
                buffer->size += 4;
                buf += 4;

                memset(buf, 0, 4);
                marks.mark[marks.cnt].id = data;
                marks.mark[marks.cnt].addr = buffer->size;
                marks.cnt++;
                buffer->size += 4;
            }
            
            pos++;
            break;
        
        
        case ADD:
            pos++;
            data = token->data[pos];
            pos++;
            data2 = token->data[pos];

            buf[0] = 0x4d;
            buf[1] = 0x01;
            buf[2] = (0xc0 + (data % 8) + (data2 % 8) * 8);
            buffer->size += 3;
            
            pos++;            
            break;
        
        case SUB:
            pos++;
            data = token->data[pos];
            pos++;
            data2 = token->data[pos];

            buf[0] = 0x4d;
            buf[1] = 0x29;
            buf[2] = (0xc0 + (data % 8) + (data2 % 8) * 8);
            buffer->size += 3;
            
            pos++;            
            break;
        
        case IMUL:
            pos++;
            data = token->data[pos];
            pos++;
            data2 = token->data[pos];

            buf[0] = 0x4d;
            buf[1] = 0x0f;
            buf[2] = 0xaf;
            buf[3] = (0xc0 + (data % 8) + (data2 % 8) * 8);
            buffer->size += 4;
            
            pos++;            
            break;
        
        case MUL:
            pos++;
            data = token->data[pos];

            buf[0] = 0x49;
            buf[1] = 0xf7;
            buf[2] = 0xe0 + (data % 8);
            buffer->size += 3;
            
            pos++;            
            break;
        
        case DIV:
            pos++;
            data = token->data[pos];

            buf[0] = 0x49;
            buf[1] = 0xf7;
            buf[2] = 0xf0 + (data % 8);
            buffer->size += 3;
            
            pos++;            
            break;
        
        case XOR:
            pos++;
            data = token->data[pos];
            pos++;
            data2 = token->data[pos];

            if(data < 8) {
                buf[0] = 0x48;
            }
            else{
                buf[0] = 0x4d;
            }
            buf[1] = 0x31;
            buf[2] = (0xc0 + (data % 8) + (data2 % 8) * 8);
            buffer->size += 3;
            
            pos++;            
            break;
        
        case CMP:
            pos++;
            data = token->data[pos];
            pos++;
            type = token->type[pos];
            data2 = token->data[pos];

            if(type == NUM) {
                buf[0] = 0x49;
                buf[1] = 0x81;
                buf[2] = 0xf8 + (data % 8);
                buf+=3;

                for(int i = 0; i < 4; i++) {
                    buf[i] = data2 & 0xff;
                    data2 >>= 8;
                }

                buffer->size += 7;
            }

            else if(type == REG){
                buf[0] = 0x4d;
                buf[1] = 0x39;
                buf[2] = (0xc0 + (data % 8) + (data2 % 8) * 8);
                buffer->size += 3;
            }

            pos++;            
            break;
        
        case JMP: {
            int jmp_type = token->data[pos] >> 8;

            if(jmp_type == 0) {
                buf[0] = 0xe9;
                buffer->size++;
                buf++;
            }
            else {
                buf[0] = 0x0f;
                buf[1] = 0x80 + jmp_type;
                buffer->size += 2;
                buf += 2;
            }

            ADD_JMP_MARK
            pos++;
            break; }
        
        case SYSCALL:
            buf[0] = 0x0f;
            buf[1] = 0x05;
            buffer->size += 2;
            pos++;
            break;
        
        default:
            fprintf(stderr, "Op not def\n");
            pos++;
            break;
    }

}

void GetMark(int addr, int ofs) {
    Mark* mark = &token->def_table.mark[token->data[pos]];
    mark->addr = ofs + addr;
    pos++;
}

int GetSectionData() {

    if(!(token->type[pos] == OTHER && token->data[pos] == SECTION_DATA)) return 0;
    pos++;
    
    // fprintf(stderr, "Data enter pos: %d\n", pos);
    int data_len = 0;

    while(!(token->type[pos] == OTHER && token->data[pos] == END)) {

        if(token->type[pos] == OP) {
            if(token->data[pos] == DQ) {
                pos += 2;
                data_len += 8;
            }
        }
        else if (token->type[pos] == MARK)
            GetMark(data_len, data_offset);
        
        if(marks.cnt >= marks.size) {
            marks.size *= 2;
            increase_mass((void**)(&marks.mark), marks.size, sizeof(Mark));
        }

    }

    return data_len;
}

void FillCodeMarks(unsigned char* code) {

    Mark* def_marks = token->def_table.mark;
    // fprintf(stderr, "Total Marks cnt: %d\n", marks.cnt);

    for(int i = 0; i < marks.cnt; i++) {

        int addr = def_marks[marks.mark[i].id & 0x7f].addr;

        if(marks.mark[i].id & 0x80) {
            addr = addr - (marks.mark[i].addr + 0x401000 + 4);
        }
        // code[marks.mark[i].addr] = addr;

        for(int j = 0; j < 4; j++) {
            code[marks.mark[i].addr + j] = addr & 0xff;
            addr >>= 8;
        }

        // fprintf(stderr, "Mark fill: %d\n", marks.mark[i].addr);

    }

}
