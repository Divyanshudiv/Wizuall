%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include "codegen.h"

extern int yylineno;  // Add this line to declare yylineno
static int temp_counter = 0;

void yyerror(const char* s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}
int yylex(void);
%}

%union {
    float fval;
    float vec[3];
    struct {
        int count;
    } flist;
    char* str;
    struct Symbol* sym;
}

%type <vec> vector_literal
%type <flist> expression_list

%token <str> IDENTIFIER
%type <sym> assignment
%token <fval> NUMBER
%token SCALAR VECTOR
%token SET_COLOR DRAW_VECTOR
%token AUXCODE_START AUXCODE_END
%token <str> AUX_TEXT
%token CROSS
%token FOR

%left '+' '-'
%left '*' '/'
%left '.'        // Add this line - dot product has same precedence as multiplication
%right UMINUS

%token IF ELSE WHILE
%token AVERAGE MAX MIN HISTOGRAM PLOT

%type <str> expression

%%


program:
      program element
    | /* empty */
    ;

element:
      declaration
    | statement
    | auxiliary_block
    ;

auxiliary_block:
    AUXCODE_START AUX_TEXT AUXCODE_END {
        emit_raw_code($2);
    }
    ;

declaration:
    VECTOR IDENTIFIER '=' vector_literal ';' {
        insert_symbol($2, TYPE_VECTOR);
        emit_line("Vector3 %s = vec_literal%d;", $2, temp_counter-1);
    }
    | VECTOR IDENTIFIER '=' expression ';' {
        insert_symbol($2, TYPE_VECTOR);
        emit_line("Vector3 %s = %s;", $2, $4);
    }
    | SCALAR IDENTIFIER '=' expression ';' {
        insert_symbol($2, TYPE_SCALAR);
        emit_line("float %s = %s;", $2, $4);
    }

vector_literal
    : '[' expression ',' expression ',' expression ']' {
        // Generate code for this literal vector
        char temp_name[32];
        sprintf(temp_name, "vec_literal%d", temp_counter++);
        emit_line("Vector3 %s = {%s, %s, %s};", temp_name, $2, $4, $6);
        
        // Store the values in the semantic value
        $$[0] = atof($2);
        $$[1] = atof($4);
        $$[2] = atof($6);
    }

statement:
      assignment
    | set_color
    | draw_vector
    | if_statement
    | while_statement
    | function_call
    | for_statement
    ;

statement_list:
    statement
  | statement_list statement
  ;

assignment:
    IDENTIFIER '=' expression ';' {
        Symbol* sym = lookup_symbol($1);
        if (!sym) {
            yyerror("Undefined variable");
        } else {
            if (sym->type == TYPE_SCALAR) {
                emit_line("float %s = %s;", $1, $3);
            } else if (sym->type == TYPE_VECTOR) {
                // For vector assignments
                emit_line("Vector3 %s = %s;", $1, $3);
            }
        }
        $$ = sym;
    }
    ;

set_color:
    SET_COLOR '(' expression ',' expression ',' expression ')' ';' {
        emit_line("graphics_set_color(%s, %s, %s);", $3, $5, $7);
    }
    ;

draw_vector:
    DRAW_VECTOR '(' IDENTIFIER ')' ';' {
        Symbol *sym = lookup_symbol($3);
        if (!sym || sym->type != TYPE_VECTOR) {
            yyerror("draw_vector requires a vector argument");
        } else {
            // Use the current color (set by set_color)
            emit_line("graphics_draw_vector(%s);", $3);
        }
    }
    ;

if_statement:
      IF '(' expression ')' '{' {
          // Start capturing statements for the 'if' block
          start_block_capture();
      } program '}' ELSE '{' {
          // Switch to capturing statements for the 'else' block
          start_else_block();
      } program '}' {
          // Emit the full if-else with the captured blocks
          emit_if_else($3);
      }

while_statement:
      WHILE '(' expression ')' '{' program '}' {
          emit_line("while (%.2f) {", $3);
          // ...emit code for $6...
          emit_line("}");
      }
    ;


function_call:
      IDENTIFIER '(' expression_list ')' ';' {
          emit_line("%s(%s);", $1, $3);
      }
      | CROSS '(' IDENTIFIER ',' IDENTIFIER ')' ';' {
        emit_line("cross_product(%s, %s);", $3, $5);
    }
    ;

for_statement:
    FOR '(' assignment expression ';' assignment ')' '{' {
        emit_line("for (%s; %s; %s) {", 
                  $3->name,      // Loop variable
                  $4,            // Condition
                  $6->name);     // Increment
        enter_scope();
    } statement_list '}' {
        emit_line("}");
        exit_scope();
    }

expression:
    expression '+' expression {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *left = lookup_symbol($1);
        Symbol *right = lookup_symbol($3);
        
        if (left && right && left->type == TYPE_VECTOR && right->type == TYPE_VECTOR) {
            // Vector addition
            emit_line("Vector3 %s = {%s.x + %s.x, %s.y + %s.y, %s.z + %s.z};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
            emit_line("graphics_visualize_vector_add(%s, %s, %s);", $1, $3, temp_name);
        }
        else if (!left || !right || left->type == TYPE_SCALAR || right->type == TYPE_SCALAR) {
            // Scalar addition
            emit_line("float %s = %s + %s;", temp_name, $1, $3);
        }
        
        $$ = strdup(temp_name);
    }
    | expression '-' expression {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *left = lookup_symbol($1);
        Symbol *right = lookup_symbol($3);
        
        if (left && right && left->type == TYPE_VECTOR && right->type == TYPE_VECTOR) {
            emit_line("Vector3 %s = {%s.x - %s.x, %s.y - %s.y, %s.z - %s.z};", 
                    temp_name, $1, $3, $1, $3, $1, $3);
        }
        else {
            emit_line("float %s = %s - %s;", temp_name, $1, $3);
        }
        
        $$ = strdup(temp_name);
    }
    | expression '*' expression {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *left = lookup_symbol($1);
        Symbol *right = lookup_symbol($3);
        
        // Special case for numeric literal multiplication with vector
        if (strncmp($1, "num", 3) == 0 && right && right->type == TYPE_VECTOR) {
            // Numeric literal * vector
            emit_line("Vector3 %s = {%s * %s.x, %s * %s.y, %s * %s.z};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        else if (left && left->type == TYPE_VECTOR && strncmp($3, "num", 3) == 0) {
            // Vector * numeric literal
            emit_line("Vector3 %s = {%s.x * %s, %s.y * %s, %s.z * %s};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        else if (left && right && left->type == TYPE_SCALAR && right->type == TYPE_VECTOR) {
            // Scalar variable * vector
            emit_line("Vector3 %s = {%s * %s.x, %s * %s.y, %s * %s.z};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        else if (left && right && left->type == TYPE_VECTOR && right->type == TYPE_SCALAR) {
            // Vector * scalar variable
            emit_line("Vector3 %s = {%s.x * %s, %s.y * %s, %s.z * %s};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        else {
            // Default scalar multiplication
            emit_line("float %s = %s * %s;", temp_name, $1, $3);
        }
        
        $$ = strdup(temp_name);
    }
    | expression '/' expression {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *left = lookup_symbol($1);
        Symbol *right = lookup_symbol($3);
        
        // Vector divided by numeric literal
        if (left && left->type == TYPE_VECTOR && strncmp($3, "num", 3) == 0) {
            emit_line("Vector3 %s = {%s.x / %s, %s.y / %s, %s.z / %s};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        // Vector divided by scalar variable
        else if (left && right && left->type == TYPE_VECTOR && right->type == TYPE_SCALAR) {
            emit_line("Vector3 %s = {%s.x / %s, %s.y / %s, %s.z / %s};", 
                      temp_name, $1, $3, $1, $3, $1, $3);
        }
        else {
            // Default scalar division
            emit_line("float %s = %s / %s;", temp_name, $1, $3);
        }
        
        $$ = strdup(temp_name);
    }
    | '-' expression %prec UMINUS {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *operand = lookup_symbol($2);
        
        if (!operand) {
            emit_line("float %s = -%s;", temp_name, $2);
        }
        else if (operand->type == TYPE_SCALAR) {
            emit_line("float %s = -%s;", temp_name, $2);
        }
        else if (operand->type == TYPE_VECTOR) {
            emit_line("Vector3 %s = {-%s.x, -%s.y, -%s.z};", 
                      temp_name, $2, $2, $2);
        }
        
        $$ = strdup(temp_name);
    }
    | NUMBER {
        // Convert number to a variable name
        char temp_name[32];
        sprintf(temp_name, "num%d", temp_counter++);
        
        // Emit code to define the number
        emit_line("float %s = %.6f;", temp_name, $1);
        
        // Return the variable name
        $$ = strdup(temp_name);
    }
    | IDENTIFIER {
        // Just return the identifier name
        $$ = strdup($1);
    }
    | expression '.' expression {
        char temp_name[32];
        sprintf(temp_name, "temp%d", temp_counter++);
        
        Symbol *left = lookup_symbol($1);
        Symbol *right = lookup_symbol($3);
        
        if ((left && left->type == TYPE_VECTOR) && (right && right->type == TYPE_VECTOR)) {
            emit_line("float %s = %s.x * %s.x + %s.y * %s.y + %s.z * %s.z;", 
                      temp_name, $1, $3, $1, $3, $1, $3);
            emit_line("// Dot product of %s and %s", $1, $3);
        }
        else {
            yyerror("Dot product requires two vectors");
            emit_line("float %s = 0.0;", temp_name);
        }
        
        $$ = strdup(temp_name);
    }
    ;

expression_list:
      expression { 
          $$.count = 1; 
      }
    | expression_list ',' expression {
          $$.count = $1.count + 1;
      }
    ;

%%


int main() {
    printf("Starting WIZUALL Parser\n");
    init_codegen("output.c");
    int ret = yyparse();
    close_codegen();
    return ret;
}
