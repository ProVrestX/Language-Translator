#ifndef TOKENIZER_H
#define TOKENIZER_H

#define SKIP_TRASH \
    while (*text <= ' ' && *text) text++;

#define CHK_SYMBOL(case_if, op) \
    case case_if: \
        token->data[token->size] = op; \
        token->size++; \
        break;

#define SKP_SYMBOL(case_if) \
    case case_if: \
        break;

Token* Tokenizer(char* text);
Token* CreateToken(int size);
void DestructToken(Token* token);

#endif