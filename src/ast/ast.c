#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "ast/ast.h"
#include "helper/helper.h"

static Vars* tab = NULL;

void report_error(char* msg) { fflush(stdout); printf("Error: %s\n", msg); exit(1); }

static Vars* search_var(char* name) {
    Vars* l_aux = tab;
    while (l_aux != NULL) {
        if (strcmp(name, l_aux->name) == 0) 
            return l_aux;
        l_aux = l_aux->prox;    
    }
    return NULL;
}

static Vars* new_var(char* name) {
    Vars* p = calloc(1, sizeof(Vars));
    strncpy(p->name, name, 49);
    p->prox = tab;
    tab = p;
    return p;
}

Ast* newNode(int type, Ast* l, Ast* r) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = type;
    n->left = l;
    n->right = r;
    return n;
}

Ast* newFloat(float v) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = NODE_CONST;
    n->value.type = T_FLOAT;
    n->value.as.f = v;
    return n;
}

Ast* newInt(int v) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = NODE_CONST;
    n->value.type = T_INT;
    n->value.as.i = v;
    return n;
}

Ast* newStr(char* s) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = NODE_CONST;
    n->value.type = T_STRING;
    n->value.as.s = strdup(s);
    return n;
}

Ast* newVar(char* name) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = NODE_VAR;
    strncpy(n->name, name, 49);
    return n;
}

Ast* newNamed(int type, char* name, Ast* l) {
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = type;
    strncpy(n->name, name, 49);
    n->left = l;
    return n;
}

Ast * newCmp(int op_type, Ast *l, Ast *r) {
	Ast *new = calloc(1, sizeof(Ast));
	switch(op_type){
		case 1: new->nodetype = NODE_G;  break;
		case 2: new->nodetype = NODE_L;  break;
		case 3: new->nodetype = NODE_GE; break;
		case 4: new->nodetype = NODE_LE; break;
		case 5: new->nodetype = NODE_E;  break;
		case 6: new->nodetype = NODE_D;  break;
	}
	new->left = l;
	new->right = r;
	return new;
}

Ast * newFlow(int nodetype, Ast *cond, Ast *l, Ast *r) {
	Ast *new = calloc(1, sizeof(Ast));
	new->nodetype = nodetype;
	new->cond = cond;
	new->left = l;
	new->right = r;
	return new;
}

Ast* newArray(int nodetype, char* name, int size){
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = nodetype;
    n->size     = size; 
    strncpy(n->name, name, 49);
    return n;
}

Ast* newArrayAtr(int nodetype, char* name, Ast* idx, Ast* val){
    Ast* n = calloc(1, sizeof(Ast));
    n->nodetype = nodetype;
    strncpy(n->name, name, 49);
    n->left  = idx;
    n->right = val;
    return n;
}

void set_type(Ast* n, int t) {
    if (!n) return;
    if (n->nodetype == NODE_BLOCO) { set_type(n->left, t); set_type(n->right, t); }
    else n->vtype = t;
}
    
Value eval(Ast* n) {
    if (!n) return mkInt(0);
    switch (n->nodetype) {
        case NODE_CONST: return n->value;
        case NODE_VAR: {
            Vars* p = search_var(n->name);
            if (!p) { report_error("Variable not defined"); return mkInt(0); }
            if (p->size > 0) { report_error("Array needs an index"); return mkInt(0); }
            return p->vvalue;
        }
        case NODE_ADD: case NODE_SUB: case NODE_MUL: case NODE_DIV:
            return arith(n->nodetype, eval(n->left), eval(n->right));
        case NODE_G: case NODE_L: case NODE_GE: case NODE_LE: case NODE_E: case NODE_D:
            return cmp(n->nodetype, eval(n->left), eval(n->right));
        case NODE_SQRT: case NODE_SIN: case NODE_COS: case NODE_TAN: case NODE_LOG:
                return mathfn(n->nodetype, eval(n->left));
        case NODE_POW: {
            Value a = eval(n->left), b = eval(n->right);
            if (a.type == T_STRING || b.type == T_STRING) { report_error("Type mismatch"); return mkInt(0); }
            return mkFloat(powf(tof(a), tof(b)));
        }
        case NODE_ABS: {
            Value v = eval(n->left);
            if (v.type == T_STRING) { report_error("Type mismatch"); return mkInt(0); }
            if (v.type == T_INT) return mkInt(abs(v.as.i));
            return mkFloat(fabs(v.as.f));
        }
        case NODE_NEG: {
            Value v = eval(n->left);
            if (v.type == T_STRING) { report_error("Type mismatch"); return mkInt(0); }
            if (v.type == T_INT) return mkInt(-v.as.i);
            return mkFloat(-v.as.f);
        }
        case NODE_DECL: {
            if (search_var(n->name)) { report_error("Variable already declared"); return mkInt(0); }
            Vars* p = new_var(n->name);
            p->vtype = n->vtype;
            if (n->left) {
                Value v = eval(n->left);
                if (!assignable(p->vtype, v.type)) { report_error("Type mismatch"); return mkInt(0); }
                p->vvalue = coerce(p->vtype, v);
            } else {
                p->vvalue = p->vtype == T_STRING ? mkStr(strdup("")) : coerce(p->vtype, mkInt(0));
            }
            return p->vvalue;
        }
        case NODE_ATRIB: {
            Vars* p = search_var(n->name);
            if (!p) { report_error("Variable not defined"); return mkInt(0); }
            if (p->size > 0) { report_error("Array needs an index"); return mkInt(0); }
            Value v = eval(n->left);
            if (!assignable(p->vtype, v.type)) { report_error("Type mismatch"); return p->vvalue; }
            p->vvalue = coerce(p->vtype, v);
            return p->vvalue;
        }
        case NODE_ARRAY: {
            if (search_var(n->name)) { report_error("Variable already declared"); return mkInt(0); }
            Vars* p = new_var(n->name);
            p->vtype = n->vtype;
            p->size  = n->size;
            p->arr   = calloc(n->size, sizeof(Value));
            for (int i = 0; i < n->size; i++)
                p->arr[i] = (p->vtype == T_STRING) ? mkStr(strdup("")) : coerce(p->vtype, mkInt(0));
            return mkInt(0);
        }
        case NODE_ARRAY_READ: {
            Vars* p = search_var(n->name);
            if (!p) { report_error("Variable not defined"); return mkInt(0); }
            if (p->size == 0) { report_error("Not an array"); return mkInt(0); }
            Value idx = eval(n->left);
            if (idx.type != T_INT) { report_error("Type mismatch"); return mkInt(0); }
            if (idx.as.i < 0 || idx.as.i >= p->size) { report_error("Index out of bounds"); return mkInt(0); }
            return p->arr[idx.as.i];
        }
         case NODE_ARRAY_ATR: {
            Vars* p = search_var(n->name);
            if (!p) { report_error("Variable not defined"); return mkInt(0); }
            if (p->size == 0) { report_error("Not an array"); return mkInt(0); }
            Value idx = eval(n->left);
            if (idx.type != T_INT) { report_error("Type mismatch"); return mkInt(0); }
            if (idx.as.i < 0 || idx.as.i >= p->size) { report_error("Index out of bounds"); return mkInt(0); }
            Value val = eval(n->right);
            if (!assignable(p->vtype, val.type)) { report_error("Type mismatch"); return mkInt(0); }
            p->arr[idx.as.i] = coerce(p->vtype, val);
            return p->arr[idx.as.i];
        }
        case NODE_PRINT: {
            Value v = eval(n->left);
            if (v.type == T_INT)   printf("%d\n", v.as.i);
            else if (v.type == T_FLOAT) printf("%g\n", v.as.f);
            else printf("%s\n", v.as.s);
            return v;
        }
        case NODE_INPUT: {
            Vars* p = search_var(n->name);
            if (!p) { report_error("Variable not defined"); return mkInt(0); }
            if (p->size > 0) { report_error("Array needs an index"); return mkInt(0); }
            if (p->vtype == T_INT) { 
                int x;   
                if (scanf("%d", &x) == 1) p->vvalue = mkInt(x);   
                else report_error("Invalid input"); 
            }
            if (p->vtype == T_FLOAT) { 
                float x; 
                if (scanf("%f", &x) == 1) p->vvalue = mkFloat(x); 
                else report_error("Invalid input"); 
            }
            if (p->vtype == T_STRING){ 
                char buf[256]; 
                if (scanf("%255s", buf) == 1) p->vvalue = mkStr(strdup(buf)); 
                else report_error("Invalid input"); 
            }
            return p->vvalue;
        }
        case NODE_IF:
            if (truthy(eval(n->cond)))
                eval(n->left);
            return mkInt(0);
        case NODE_IFELSE:
            if (truthy(eval(n->cond)))
                eval(n->left);
            else
                eval(n->right);
            return mkInt(0);
        case NODE_WHILE:
            while(truthy(eval(n->cond))) {
                eval(n->left);
            } return mkInt(0); 
        case NODE_BLOCO:
            eval(n->left);
            return eval(n->right);
    }
    return mkInt(0);
}