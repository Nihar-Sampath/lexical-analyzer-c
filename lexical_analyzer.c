#include "lexical_analyzer.h"

Status do_lexical_analysis(char *filename)
{
    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        printf("Couldn't open \"%s\"\n", filename);
        return L_FAILURE;
    }

    char buffer[100];

    int buffer_index = 0;

    int line = 1;
    int column = 0;

    int ch;

    while ((ch = fgetc(fptr)) != EOF)
    {
        column++;

        /* -------------------------------------------------
           WHITESPACE
           ------------------------------------------------- */

        if (isspace(ch))
        {
            if (buffer_index > 0)
            {
                buffer[buffer_index] = '\0';

                if (is_keyword(buffer))
                {
                    print_token(TOKEN_KEYWORD,
                                buffer,
                                line,
                                column - buffer_index);
                }
                else
                {
                    print_token(TOKEN_IDENTIFIER,
                                buffer,
                                line,
                                column - buffer_index);
                }

                buffer_index = 0;
            }

            if (ch == '\n')
            {
                line++;
                column = 0;
            }

            continue;
        }


        /* -------------------------------------------------
           IDENTIFIER / KEYWORD
           ------------------------------------------------- */

        if (isalpha(ch) || ch == '_')
        {
            if (buffer_index < 99)
            {
                buffer[buffer_index++] = ch;
            }
            else
            {
                printf("Error: identifier too long at "
                       "line %d, column %d\n",
                       line,
                       column);

                fclose(fptr);
                return L_FAILURE;
            }

            /*
             * Keep reading identifier characters.
             *
             * Example:
             *
             * int
             * sum
             * variable123
             * _value
             */

            while ((ch = fgetc(fptr)) != EOF)
            {
                if (isalnum(ch) || ch == '_')
                {
                    column++;

                    if (buffer_index < 99)
                    {
                        buffer[buffer_index++] = ch;
                    }
                    else
                    {
                        printf("Error: identifier too long "
                               "at line %d\n",
                               line);

                        fclose(fptr);
                        return L_FAILURE;
                    }
                }
                else
                {
                    /*
                     * Current character does NOT belong
                     * to the identifier.
                     *
                     * Put it back so the main loop can
                     * process it.
                     */

                    ungetc(ch, fptr);
                    break;
                }
            }

            buffer[buffer_index] = '\0';

            print_token(
                is_keyword(buffer)
                    ? TOKEN_KEYWORD
                    : TOKEN_IDENTIFIER,
                buffer,
                line,
                column - buffer_index + 1
            );

            buffer_index = 0;

            continue;
        }


        /* -------------------------------------------------
           NUMBER
           ------------------------------------------------- */

        if (isdigit(ch))
        {
            int is_float = 0;

            buffer[buffer_index++] = ch;

            while ((ch = fgetc(fptr)) != EOF)
            {
                if (isdigit(ch))
                {
                    column++;

                    if (buffer_index < 99)
                    {
                        buffer[buffer_index++] = ch;
                    }
                }
                else if (ch == '.' && !is_float)
                {
                    is_float = 1;
                    column++;

                    if (buffer_index < 99)
                    {
                        buffer[buffer_index++] = ch;
                    }
                }
                else
                {
                    ungetc(ch, fptr);
                    break;
                }
            }

            buffer[buffer_index] = '\0';

            print_token(
                is_float
                    ? TOKEN_FLOAT
                    : TOKEN_INTEGER,
                buffer,
                line,
                column - buffer_index + 1
            );

            buffer_index = 0;

            continue;
        }


        /* -------------------------------------------------
           STRING
           ------------------------------------------------- */

        if (ch == '"')
        {
            buffer_index = 0;

            buffer[buffer_index++] = '"';

            int closed = 0;

            while ((ch = fgetc(fptr)) != EOF)
            {
                column++;

                if (buffer_index < 99)
                {
                    buffer[buffer_index++] = ch;
                }

                if (ch == '"')
                {
                    closed = 1;
                    break;
                }

                if (ch == '\n')
                {
                    line++;
                    column = 0;
                }
            }

            if (!closed)
            {
                printf("Error: unterminated string at "
                       "line %d\n",
                       line);

                fclose(fptr);
                return L_FAILURE;
            }

            buffer[buffer_index] = '\0';

            print_token(TOKEN_STRING,
                        buffer,
                        line,
                        column - buffer_index + 1);

            buffer_index = 0;

            continue;
        }


        /* -------------------------------------------------
           CHARACTER
           ------------------------------------------------- */

        if (ch == '\'')
        {
            buffer_index = 0;

            buffer[buffer_index++] = '\'';

            int closed = 0;

            while ((ch = fgetc(fptr)) != EOF)
            {
                column++;

                if (buffer_index < 99)
                {
                    buffer[buffer_index++] = ch;
                }

                if (ch == '\'')
                {
                    closed = 1;
                    break;
                }

                if (ch == '\n')
                {
                    line++;
                    column = 0;
                }
            }

            if (!closed)
            {
                printf("Error: unterminated character "
                       "literal at line %d\n",
                       line);

                fclose(fptr);
                return L_FAILURE;
            }

            buffer[buffer_index] = '\0';

            print_token(TOKEN_CHARACTER,
                        buffer,
                        line,
                        column - buffer_index + 1);

            buffer_index = 0;

            continue;
        }


        /* -------------------------------------------------
           TWO CHARACTER OPERATORS
           ------------------------------------------------- */

        if (ch == '=')
        {
            int next = fgetc(fptr);

            if (next == '=')
            {
                column++;

                print_token(TOKEN_EQUAL,
                            "==",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_ASSIGN,
                            "=",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '!')
        {
            int next = fgetc(fptr);

            if (next == '=')
            {
                column++;

                print_token(TOKEN_NOT_EQUAL,
                            "!=",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_LOGICAL_NOT,
                            "!",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '<')
        {
            int next = fgetc(fptr);

            if (next == '=')
            {
                column++;

                print_token(TOKEN_LESS_EQUAL,
                            "<=",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_LESS,
                            "<",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '>')
        {
            int next = fgetc(fptr);

            if (next == '=')
            {
                column++;

                print_token(TOKEN_GREATER_EQUAL,
                            ">=",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_GREATER,
                            ">",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '+')
        {
            int next = fgetc(fptr);

            if (next == '+')
            {
                column++;

                print_token(TOKEN_INCREMENT,
                            "++",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_PLUS,
                            "+",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '-')
        {
            int next = fgetc(fptr);

            if (next == '-')
            {
                column++;

                print_token(TOKEN_DECREMENT,
                            "--",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_MINUS,
                            "-",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '&')
        {
            int next = fgetc(fptr);

            if (next == '&')
            {
                column++;

                print_token(TOKEN_LOGICAL_AND,
                            "&&",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_BITWISE_AND,
                            "&",
                            line,
                            column);
            }

            continue;
        }


        if (ch == '|')
        {
            int next = fgetc(fptr);

            if (next == '|')
            {
                column++;

                print_token(TOKEN_LOGICAL_OR,
                            "||",
                            line,
                            column - 1);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fptr);
                }

                print_token(TOKEN_BITWISE_OR,
                            "|",
                            line,
                            column);
            }

            continue;
        }


        /* -------------------------------------------------
           SINGLE CHARACTER OPERATORS
           ------------------------------------------------- */

        switch (ch)
        {
            case '*':
                print_token(TOKEN_MULTIPLY,
                            "*",
                            line,
                            column);
                break;

            case '/':
                print_token(TOKEN_DIVIDE,
                            "/",
                            line,
                            column);
                break;

            case '%':
                print_token(TOKEN_MODULO,
                            "%",
                            line,
                            column);
                break;

            case '^':
                print_token(TOKEN_BITWISE_XOR,
                            "^",
                            line,
                            column);
                break;


            /* -------------------------------------------------
               BRACKETS
               ------------------------------------------------- */

            case '(':
                print_token(TOKEN_LPAREN,
                            "(",
                            line,
                            column);
                break;

            case ')':
                print_token(TOKEN_RPAREN,
                            ")",
                            line,
                            column);
                break;

            case '{':
                print_token(TOKEN_LBRACE,
                            "{",
                            line,
                            column);
                break;

            case '}':
                print_token(TOKEN_RBRACE,
                            "}",
                            line,
                            column);
                break;

            case '[':
                print_token(TOKEN_LBRACKET,
                            "[",
                            line,
                            column);
                break;

            case ']':
                print_token(TOKEN_RBRACKET,
                            "]",
                            line,
                            column);
                break;


            /* -------------------------------------------------
               SEPARATORS
               ------------------------------------------------- */

            case ';':
                print_token(TOKEN_SEMICOLON,
                            ";",
                            line,
                            column);
                break;

            case ',':
                print_token(TOKEN_COMMA,
                            ",",
                            line,
                            column);
                break;


            /* -------------------------------------------------
               INVALID CHARACTER
               ------------------------------------------------- */

            default:
                printf("LEXICAL ERROR: invalid character "
                       "'%c' at line %d, column %d\n",
                       ch,
                       line,
                       column);

                fclose(fptr);

                return L_FAILURE;
        }
    }


    /* -----------------------------------------------------
       EOF
       ----------------------------------------------------- */

    print_token(TOKEN_EOF,
                "EOF",
                line,
                column + 1);

    fclose(fptr);

    return L_SUCCESS;
}

/* ---------------------------------------------------------
   KEYWORDS
   --------------------------------------------------------- */

int is_keyword(const char *str)
{
    const char *keywords[] =
    {
        "auto",
        "break",
        "case",
        "char",
        "const",
        "continue",
        "default",
        "do",
        "double",
        "else",
        "enum",
        "extern",
        "float",
        "for",
        "goto",
        "if",
        "int",
        "long",
        "register",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "struct",
        "switch",
        "typedef",
        "union",
        "unsigned",
        "void",
        "volatile",
        "while"
    };

    int count = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}


/* ---------------------------------------------------------
   TOKEN NAME
   --------------------------------------------------------- */

const char *token_name(TokenType type)
{
    switch (type)
    {
        case TOKEN_KEYWORD:
            return "KEYWORD";

        case TOKEN_IDENTIFIER:
            return "IDENTIFIER";

        case TOKEN_INTEGER:
            return "INTEGER";

        case TOKEN_FLOAT:
            return "FLOAT";

        case TOKEN_PLUS:
            return "PLUS";

        case TOKEN_MINUS:
            return "MINUS";

        case TOKEN_MULTIPLY:
            return "MULTIPLY";

        case TOKEN_DIVIDE:
            return "DIVIDE";

        case TOKEN_MODULO:
            return "MODULO";

        case TOKEN_ASSIGN:
            return "ASSIGN";

        case TOKEN_EQUAL:
            return "EQUAL";

        case TOKEN_NOT_EQUAL:
            return "NOT_EQUAL";

        case TOKEN_LESS:
            return "LESS";

        case TOKEN_GREATER:
            return "GREATER";

        case TOKEN_LESS_EQUAL:
            return "LESS_EQUAL";

        case TOKEN_GREATER_EQUAL:
            return "GREATER_EQUAL";

        case TOKEN_INCREMENT:
            return "INCREMENT";

        case TOKEN_DECREMENT:
            return "DECREMENT";

        case TOKEN_LOGICAL_AND:
            return "LOGICAL_AND";

        case TOKEN_LOGICAL_OR:
            return "LOGICAL_OR";

        case TOKEN_LOGICAL_NOT:
            return "LOGICAL_NOT";

        case TOKEN_BITWISE_AND:
            return "BITWISE_AND";

        case TOKEN_BITWISE_OR:
            return "BITWISE_OR";

        case TOKEN_BITWISE_XOR:
            return "BITWISE_XOR";

        case TOKEN_LPAREN:
            return "LPAREN";

        case TOKEN_RPAREN:
            return "RPAREN";

        case TOKEN_LBRACE:
            return "LBRACE";

        case TOKEN_RBRACE:
            return "RBRACE";

        case TOKEN_LBRACKET:
            return "LBRACKET";

        case TOKEN_RBRACKET:
            return "RBRACKET";

        case TOKEN_SEMICOLON:
            return "SEMICOLON";

        case TOKEN_COMMA:
            return "COMMA";

        case TOKEN_STRING:
            return "STRING";

        case TOKEN_CHARACTER:
            return "CHARACTER";

        case TOKEN_EOF:
            return "EOF";

        default:
            return "UNKNOWN";
    }
}


/* ---------------------------------------------------------
   PRINT TOKEN
   --------------------------------------------------------- */

void print_token(TokenType type,
                 const char *lexeme,
                 int line,
                 int column)
{
    printf("%-16s %-20s Line: %-4d Column: %-4d\n",
           token_name(type),
           lexeme,
           line,
           column);
}


/* ---------------------------------------------------------
   PROCESS WORD
   --------------------------------------------------------- */

void process_word(char *buffer, int line, int column)
{
    buffer[column] = '\0';

    if (is_keyword(buffer))
    {
        print_token(TOKEN_KEYWORD,
                    buffer,
                    line,
                    column);
    }
    else
    {
        print_token(TOKEN_IDENTIFIER,
                    buffer,
                    line,
                    column);
    }
}


/* ---------------------------------------------------------
   LEXICAL ANALYZER
   --------------------------------------------------------- */





// #include "lexical_analyzer.h"

// status do_lexical_analysis(char *filename)
// {
//     FILE *fptr = fopen(filename, "r");
//     if(fptr==NULL)
//     {
//         printf("Couldn't open the \"%s\" file. Pleasure make sure the file exists in the folder.\n", filename);
//         return l_failure;
//     }



// }