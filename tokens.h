#ifndef TOKENS_H
#define TOKENS_H

enum yytokentype {
    IDENTIFIER = 258,
    NUMBER,
    SCALAR,
    VECTOR,
    IF,
    ELSE,
    WHILE,
    FOR,
    DRAW_VECTOR,
    SET_COLOR,
    AUXCODE_START,
    AUXCODE_END,
    AUX_TEXT,
};

#endif
