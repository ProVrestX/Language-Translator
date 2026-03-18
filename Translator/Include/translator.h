#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include "types.h"

Bin_code* Translator(Token* token);

#define ADD_MARK \
    memset(buf, 0, 4); \
    pos++; \
    marks.mark[marks.cnt].id = token->data[pos]; \
    marks.mark[marks.cnt].addr = buffer->size; \
    marks.cnt++; \
    buffer->size += 4;

#define ADD_JMP_MARK \
    memset(buf, 0, 4); \
    pos++; \
    marks.mark[marks.cnt].id = token->data[pos] | 0b10000000; \
    marks.mark[marks.cnt].addr = buffer->size; \
    marks.cnt++; \
    buffer->size += 4;

#endif