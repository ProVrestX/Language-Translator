#include <stdio.h>
#include <stdlib.h>

#include "types.h"
#include "defines.h"
#include "tools.h"
#include "cdtor.h"
#include "graph_dump.h"
#include "create_asm.h"
#include "parser.h"
#include "tokenizer.h"

int main(int argc, char *argv[]) {

    // Node_t *head_node = _NUM(0);

    char *text = get_text_from_file("../Files/code.txt");
    printf("%s\n", text);

    Token *token = tokenizer(text);
    for(int i = 0; i < token->size; i++)
        printf("%d: %d %d\n", i, token->type[i], token->data[i]);

    Node_t *head_node = parser(token);

    graph_dump(head_node, token, "files/graph.txt");
    create_asm_file(head_node, token, "../Files/code.asm");

    free(text);
    destructor_tree(head_node);
    destructor_token(token);

    system("dot -Tsvg files/graph.txt > ../Files/graph.svg");

    return 0;
}

