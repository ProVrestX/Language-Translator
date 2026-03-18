#ifndef CREATE_BIN_H
#define CREATE_BIN_H

#include <stdlib.h>

void CreateELF(const char* filename, unsigned char* code, size_t code_size, unsigned char* data, size_t data_size);

#endif