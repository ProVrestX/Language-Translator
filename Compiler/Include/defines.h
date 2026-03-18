#ifndef DEFINES_H
#define DEFINES_H

#define MIN_CNT_VAR_IN_TOKEN 8                                                    

#define L left
#define R right

#define _NUM(num) \
    create_node(NUM, num, NULL, NULL)

#define _VAR(var) \
    create_node(VAR, var, NULL, NULL)

#define _ADD(left, right) \
    create_node(OP, ADD, left, right)

#define _SUB(left, right) \
    create_node(OP, SUB, left, right)

#define _MUL(left, right) \
    create_node(OP, MUL, left, right)

#define _DIV(left, right) \
    create_node(OP, DIV, left, right)

#define _POW(left, right) \
    create_node(OP, POW, left, right)

#define _SQRT(right) \
    create_node(OP, SQRT, NULL, right)

#define _SIN(right) \
    create_node(OP, SIN, NULL, right)

#define _COS(right) \
    create_node(OP, COS, NULL, right)

#define _IF(left, right) \
    create_node(OP, IF, left, right)

#define _WHILE(left, right) \
    create_node(OP, WHILE, left, right)

#define _PRINT(left) \
    create_node(OP, PRINT, left, NULL)

#define _ASSIGN(assign, left, right) \
    create_node(OP, assign, left, right)

#define _END_STR(left, right) \
    create_node(OP, END_STR, left, right)


#endif /* DEFINES_H */
