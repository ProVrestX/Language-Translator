#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "tools.h"
#include "bin_file.h"
#include "translator.h"
#include "tokenizer.h"

int main() {

    char *text = GetTextFromFile("../Files/code.asm");
    printf("<>\n%s\n<>\n", text);

    Token *token = Tokenizer(text);

    if(token == NULL) {
        printf("Token error\n");
        return 1;
    }

    // for(int i = 0; i < token->size; i++)
    //     printf("%d: %d %d\n", i, token->type[i], token->data[i]);

    Bin_code* bin_code = Translator(token);

    printf("Code:\n");
    for(int i = 0; i < bin_code->code_len; i++)
        printf("%02hhx ", bin_code->code[i]);
    
    printf("\nData len: %d\n", bin_code->data_len);

    // unsigned char code[] = {
    //     0xB8, 0x01, 0x00, 0x00, 0x00,  // mov rax, 1
    //     0xBF, 0x01, 0x00, 0x00, 0x00,  // mov rdi, 1
    //     0x48, 0xBE, 0x00, 0x20, 0x40,  // mov rsi, x
    //     0x00, 0x00, 0x00, 0x00, 0x00,  // mov rdx, 6
    //     0xBA, 0x06, 0x00, 0x00, 0x00,
    //     0x0F, 0x05,                    // syscall
    //     0xB8, 0x3C, 0x00, 0x00, 0x00,  // mov rax, 60
    //     0xBF, 0x2A, 0x00, 0x00, 0x00,  // mov rdi, 42
    //     0x0F, 0x05                     // syscall
    // };

    // unsigned char data[] = {
    //     0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x0A  // x: db "Hello", 0x0a
    // };

    CreateELF("out.elf", bin_code->code, bin_code->code_len, bin_code->data, bin_code->data_len);

    DestructToken(token);
    free(bin_code->code);
    return 0;
}