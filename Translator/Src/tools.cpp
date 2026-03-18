#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int GetStrLen(char* str, char symbol) {

    if(str == NULL) return -1;

    int len = 0, ip = 0;

    while(str[ip] != 0 && str[ip] != symbol) {
        len++;
        ip++;
    }

    return len;
}

int GetWordLen(char* str) {

    if(str == NULL) return -1;

    int len = 0;

    while(isalnum(str[len]) || str[len] == '_') 
        len++;

    return len;
}

int GetFileLength(FILE* file) {

    if(file == NULL) return -1;

    int pos0 = ftell(file);

    fseek(file, 0, SEEK_END);
    int length_file = ftell(file);
    fseek(file, pos0, SEEK_SET);

    return length_file;
}

char* GetTextFromFile(const char* name_file) {
    
    if(name_file == NULL) return NULL;

    FILE *file = fopen(name_file, "r");
    int length_file = GetFileLength(file);
    char *text = (char*)calloc(length_file + 1, sizeof(char));

    fread(text, sizeof(char), length_file, file);

    fclose(file);
    return text;
}

void increase_mass(void **mass, int new_len, int size_el) {
    *mass = realloc(*mass, size_el * new_len);
    return;
}
