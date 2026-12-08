#ifndef AST_H
#define AST_H

#include "helper/helper.h"

typedef enum {
    NODE_CONST, NODE_VAR, NODE_ARRAY, NODE_ARRAY_READ, NODE_ARRAY_ATR, NODE_INPUT, NODE_G, NODE_L, NODE_GE, NODE_LE, NODE_E, NODE_D, 
    NODE_ADD, NODE_SUB, NODE_MUL, NODE_DIV, NODE_POW, NODE_NEG, NODE_SQRT, NODE_SIN, NODE_COS,
    NODE_TAN, NODE_ABS, NODE_LOG, NODE_DECL, NODE_ATRIB, NODE_PRINT, NODE_BLOCO, NODE_IF, NODE_IFELSE, NODE_WHILE
} NodeType;

typedef struct ast {
    int nodetype;
    struct ast *left, *right, *cond;
    char name[50];
    Value value;
    int vtype;
    int size;
} Ast;

typedef struct vars {
    char name[50];
    Type vtype;
    Value vvalue;
    int size;
    Value* arr; 
    struct vars* prox;
} Vars;

void  report_error(char* msg);
Ast*  newNode(int type, Ast* l, Ast* r);
Ast*  newVar(char* name);
Ast*  newNamed(int type, char* name, Ast* l);
Ast * newCmp(int op_type, Ast *l, Ast *r);
Ast * newFlow(int nodetype, Ast *cond, Ast *l, Ast *r);
Ast*  newFloat(float v);
Ast*  newInt(int v);
Ast*  newStr(char* s);
Ast*  newArray(int nodetype, char* name, int size);
Ast*  newArrayAtr(int nodetype, char* name, Ast* idx, Ast* val);
Ast* newArrayRead(char* name, Ast* idx);
Value eval(Ast* n);
Value mkInt(int i);
Value mkFloat(float f);
Value mkStr(char* s);
void set_type(Ast* n, int t);

#endif