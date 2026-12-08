#include <math.h>

#include "helper/helper.h"
#include "ast/ast.h"

Value mkInt(int i)     { Value v; v.type = T_INT;    v.as.i = i; return v; }
Value mkFloat(float f) { Value v; v.type = T_FLOAT;  v.as.f = f; return v; }
Value mkStr(char* s)   { Value v; v.type = T_STRING; v.as.s = s; return v; }

int   truthy(Value v)    { return v.type == T_INT ? v.as.i != 0 : v.type == T_FLOAT ? v.as.f != 0 : 1; }
int   assignable(Type dst, Type src) { return dst == src || (dst == T_FLOAT && src == T_INT); }
Value coerce(Type dst, Value v)    { return (dst == T_FLOAT && v.type == T_INT) ? mkFloat(v.as.i) : v; }

float tof(Value v) { return v.type == T_INT ? (float)v.as.i : v.as.f; }

Value mathfn(int op, Value v) {
    if (v.type == T_STRING) { report_error("Type mismatch"); return mkInt(0); }
    float x = tof(v);
    switch (op) {
        case NODE_SQRT:
            if (x < 0) { report_error("Undefined"); return mkInt(0); }
            return mkFloat(sqrt(x));
        case NODE_LOG:
            if (x <= 0) { report_error("Undefined"); return mkInt(0); }
            return mkFloat(log10(x));
        case NODE_SIN: return mkFloat(sin(x));
        case NODE_COS: return mkFloat(cos(x));
        case NODE_TAN: return mkFloat(tan(x));
    }
    return mkInt(0);
}

Value arith(int op, Value a, Value b) {
    if (a.type == T_STRING || b.type == T_STRING) {
        report_error("Type mismatch");
        return mkInt(0);
    }

    if (a.type == T_INT && b.type == T_INT) {
        switch (op) {
            case NODE_ADD: return mkInt(a.as.i + b.as.i);
            case NODE_SUB: return mkInt(a.as.i - b.as.i);
            case NODE_MUL: return mkInt(a.as.i * b.as.i);
            case NODE_DIV: {
                if (b.as.i == 0) { report_error("Division by zero"); return mkInt(0); }
                return mkInt(a.as.i / b.as.i);
            }
        }
    }

    float x = tof(a), y = tof(b);
    switch (op) {
        case NODE_ADD: return mkFloat(x + y);
        case NODE_SUB: return mkFloat(x - y);
        case NODE_MUL: return mkFloat(x * y);
        case NODE_DIV:
            if (y == 0) { report_error("Division by zero"); return mkInt(0); }
            return mkFloat(x / y);
    }
    return mkInt(0);
}

Value cmp(int op, Value a, Value b) {
    if (a.type == T_STRING || b.type == T_STRING) {
        report_error("Type mismatch");
        return mkInt(0);
    }

    float x = tof(a), y = tof(b);
    switch (op) {
        case NODE_G:  return mkInt(x >  y);
        case NODE_L:  return mkInt(x <  y);
        case NODE_GE: return mkInt(x >= y);
        case NODE_LE: return mkInt(x <= y);
        case NODE_E:  return mkInt(x == y);
        case NODE_D:  return mkInt(x != y);
    }
    return mkInt(0);
}