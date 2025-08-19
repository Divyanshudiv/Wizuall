#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

typedef enum { TYPE_SCALAR, TYPE_VECTOR } VarType;

typedef struct Symbol {
    char* name;
    VarType type;
    int scope_level;
    union {
        float value;       // For scalar values
        float vec[3];      // For vector values
    };
    struct Symbol* next;
} Symbol;

void enter_scope();
void exit_scope();
void insert_symbol(const char* name, VarType type);
Symbol* lookup_symbol(const char* name);
Symbol* create_temp_symbol(const char* name, VarType type);
Symbol* lookup_symbol_or_temp(const char* name);
int current_scope();

#endif