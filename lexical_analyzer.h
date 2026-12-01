#ifndef LEXICAL_ANALYZER_H
#define LEXICAL_ANALYZER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum
{
    L_SUCCESS,
    L_FAILURE
} Status;

typedef enum
{
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,

    TOKEN_INTEGER,
    TOKEN_FLOAT,

    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_MODULO,

    TOKEN_ASSIGN,
    TOKEN_EQUAL,
    TOKEN_NOT_EQUAL,

    TOKEN_LESS,
    TOKEN_GREATER,
    TOKEN_LESS_EQUAL,
    TOKEN_GREATER_EQUAL,

    TOKEN_INCREMENT,
    TOKEN_DECREMENT,

    TOKEN_LOGICAL_AND,
    TOKEN_LOGICAL_OR,
    TOKEN_LOGICAL_NOT,

    TOKEN_BITWISE_AND,
    TOKEN_BITWISE_OR,
    TOKEN_BITWISE_XOR,

    TOKEN_LPAREN,
    TOKEN_RPAREN,

    TOKEN_LBRACE,
    TOKEN_RBRACE,

    TOKEN_LBRACKET,
    TOKEN_RBRACKET,

    TOKEN_SEMICOLON,
    TOKEN_COMMA,

    TOKEN_STRING,
    TOKEN_CHARACTER,

    TOKEN_EOF
} TokenType;

typedef struct
{
    TokenType type;
    char *lexeme;
    int line;
    int column;
} Token;

Status do_analysis(const char *filename);

int is_keyword(const char *str);
const char *token_name(TokenType type);
void print_token(TokenType type, 
                 const char *lexeme,
                 int line, 
                 int column);
void process_word(char *buffer, int line, int column);

#endif