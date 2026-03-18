#ifndef TOOLS_H
#define TOOLS_H

int GetStrLen(char* str, char symbol);
int GetWordLen(char* str);
int GetFileLength(FILE* file);
char* GetTextFromFile(const char* name_file);
void increase_mass(void **mass, int new_len, int size_el);

#endif