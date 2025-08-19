#include "symbol_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Symbol* symbol_table = NULL;
static int scope_level = 0;
static int temp_counter = 0;

void enter_scope() {
    scope_level++;
}

void exit_scope() {
    // Remove all symbols from the current scope
    Symbol* current = symbol_table;
    Symbol* prev = NULL;
    
    while (current != NULL) {
        if (current->scope_level == scope_level) {
            Symbol* to_delete = current;
            
            if (prev == NULL) {
                symbol_table = current->next;
                current = symbol_table;
            } else {
                prev->next = current->next;
                current = current->next;
            }
            
            free(to_delete->name);
            free(to_delete);
        } else {
            prev = current;
            current = current->next;
        }
    }
    
    scope_level--;
}

void insert_symbol(const char* name, VarType type) {
    Symbol* sym = (Symbol*)malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = type;
    sym->scope_level = scope_level;
    sym->next = symbol_table;
    symbol_table = sym;
}

Symbol* lookup_symbol(const char* name) {
    Symbol* current = symbol_table;
    
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

Symbol* create_temp_symbol(const char* name, VarType type) {
    Symbol* sym = (Symbol*)malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = type;
    sym->scope_level = scope_level;
    sym->next = symbol_table;
    symbol_table = sym;
    return sym;
}

Symbol* lookup_symbol_or_temp(const char* name) {
    // First check if it's a number (not a symbol)
    char* endptr;
    strtof(name, &endptr);
    if (*endptr == '\0') {
        // This is a number, create a temporary scalar symbol
        char temp_name[20];
        sprintf(temp_name, "num%d", temp_counter++);
        Symbol* sym = create_temp_symbol(temp_name, TYPE_SCALAR);
        sym->value = atof(name);
        return sym;
    }
    
    // Otherwise look it up
    return lookup_symbol(name);
}

int current_scope() {
    return scope_level;
}