#ifndef HELPER_H
#define HELPER_H

typedef enum { T_INT, T_FLOAT, T_STRING } Type;

typedef struct {
    Type type;
    union { int i; float f; char* s; } as;
} Value;

Value mkInt(int i);
Value mkFloat(float f);
Value mkStr(char* s);
float tof(Value v);
int   truthy(Value v);
int   assignable(Type dst, Type src);
Value coerce(Type dst, Value v);
Value arith(int op, Value a, Value b);
Value cmp(int op, Value a, Value b);
Value mathfn(int op, Value v);

#endif