#ifndef MY_LEXICAL_ANALYZER_H
#define MY_LEXICAL_ANALYZER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    l_success,
    l_failure
} Status;

typedef enum {
    KEYWORD,
    IDENTIFIER,

    INTEGER,
    FLOAT,

    PLUS,
    MINUS,
    DIVISION,
    MULTIPLICATION,
    MODULO,

    ASSIGN,
    EQUAL,
    NOT_EQUAL,

    LESS,
    GREATER,
    LESS_EQUAL,
    GREATER_EQUAL,

    INCREMENT,
    DECREMENT,

    LOGICAL_AND,
    LOGICAL_OR,
    LOGICAL_NOT,

    BITWISE_AND,
    BITWISE_OR,
    BITWISE_XOR,

    LPAREN,
    RPAREN,

    LBRACE,
    RBRACE,

    LBRACKET,
    RBRACKET,

    SEMICOLON,
    COMMA,

    STRING,
    CHARACTER,

    PRE_INCLUDE, 
    PRE_DEFINE,  

    TOKEN_EOF
} TokenType;

typedef struct 
{
    TokenType type;
    int line;
    int col;
    char *lexeme;
}Token;


Status do_analysis(const char *filename);
const char *token_name(TokenType type);
int is_keyword(const char *str);
void print_token(TokenType type, const char *str, int line, int col);
void print_word(char *buffer, int line, int col);
        
#endif