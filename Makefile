all: wiz

wiz: parser.tab.o lex.yy.o symbol_table.o codegen.o
	gcc -o wiz parser.tab.o lex.yy.o symbol_table.o codegen.o -lm

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

symbol_table.o: symbol_table.c symbol_table.h
	gcc -c symbol_table.c

codegen.o: codegen.c codegen.h
	gcc -c codegen.c

run: output
	./output

output: output.c
	gcc output.c -o output -lGL -lGLU -lglut -lm

clean:
	rm -f wiz *.o parser.tab.c parser.tab.h lex.yy.c output