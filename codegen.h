#ifndef CODEGEN_H
#define CODEGEN_H

void init_codegen(const char* filename);
void emit_line(const char* fmt, ...);
void close_codegen();
void start_block_capture();
void start_else_block();
void emit_if_else(const char* condition);
void emit_raw_code(const char* code);  // Add this function declaration

#endif