#include "my_lexical_analyzer.h"

static const char *keywords[] =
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
    "while",
    NULL
};

const char *token_name(TokenType type)
{
    switch (type)
    {
        case KEYWORD:           return "KEYWORD";
        case IDENTIFIER:        return "IDENTIFIER";

        case INTEGER:           return "INTEGER";
        case FLOAT:             return "FLOAT";

        case PLUS:              return "PLUS";
        case MINUS:             return "MINUS";
        case DIVISION:          return "DIVISION";
        case MULTIPLICATION:    return "MULTIPLICATION";
        case MODULO:            return "MODULO";

        case ASSIGN:            return "ASSIGN";
        case EQUAL:             return "EQUAL";
        case NOT_EQUAL:         return "NOT_EQUAL";

        case LESS:              return "LESS";
        case GREATER:           return "GREATER";
        case LESS_EQUAL:        return "LESS_EQUAL";
        case GREATER_EQUAL:     return "GREATER_EQUAL";

        case INCREMENT:         return "INCREMENT";
        case DECREMENT:         return "DECREMENT";

        case LOGICAL_AND:       return "LOGICAL_AND";
        case LOGICAL_OR:        return "LOGICAL_OR";
        case LOGICAL_NOT:       return "LOGICAL_NOT";

        case BITWISE_AND:       return "BITWISE_AND";
        case BITWISE_OR:        return "BITWISE_OR";
        case BITWISE_XOR:       return "BITWISE_XOR";

        case LPAREN:            return "LPAREN";
        case RPAREN:            return "RPAREN";

        case LBRACE:            return "LBRACE";
        case RBRACE:            return "RBRACE";

        case LBRACKET:          return "LBRACKET";
        case RBRACKET:          return "RBRACKET";

        case SEMICOLON:         return "SEMICOLON";
        case COMMA:             return "COMMA";

        case STRING:            return "STRING";
        case CHARACTER:         return "CHARACTER";

        case PRE_INCLUDE:       return "PREPROCESSOR_INCLUDE";
        case PRE_DEFINE:        return "PREPROCESSOR_DEFINE";

        case TOKEN_EOF:         return "TOKEN_EOF";

        default:                return "UNKNOWN";
    }
}

int is_keyword(const char *str)
{
    int i = 0;
    while (keywords[i]!=NULL)
        if (strcmp(str, keywords[i++]) == 0)
            return 1;

    return 0;
}

void print_token(TokenType type, const char *str, int line, int col)
{
    printf("%-20s %-20s Line: %-4d Col: %-4d\n", token_name(type), str, line, col);
}

void print_word(char *buffer, int line, int col)
{
    if (is_keyword(buffer))
        print_token(KEYWORD, buffer, line, col);
    else
        print_token(IDENTIFIER, buffer, line, col);
}

Status do_analysis(const char *filename)
{
    FILE *fp;

    int ch, next, line=1, col=1, index;

    char buffer[1024];

    fp=fopen(filename, "r");
    if (fp==NULL)
    {
        perror("Error opening file");
        return l_failure;
    }

    printf("\n===============================================================\n");
    printf("                    LEXICAL ANALYSIS");
    printf("\n===============================================================\n");

    printf("%-20s %-20s %-10s %-10s\n", "TOKEN", "LEXEME", "LINE", "COLUMN");
    printf("---------------------------------------------------------------\n");

    while ((ch=fgetc(fp))!=EOF)
    {

        if (ch==' ' || ch=='\t' || ch=='\r')
        {
            col++;
            continue;
        }

        if (ch == '\n')
        {
            line++;
            col = 1;
            continue;
        }

        if (isalpha(ch) || ch=='_')
        {
            int start=col;
            index=0;
            do
            {
                if (index < (int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                ch = fgetc(fp);
                col++;
            } while (isalnum(ch) || ch=='_');

            buffer[index]='\0';

            if (ch != EOF)
            {
                ungetc(ch, fp);
                col--;
            }

            print_word(buffer, line, start);
            continue;
        }

        if (isdigit(ch))
        {
            int start=col;
            int is_float=0;
            index=0;

            while (isdigit(ch))
            {
                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                ch=fgetc(fp);
                col++;
            }

            if(ch=='.')
            {
                is_float=1;

                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                ch=fgetc(fp);
                col++;

                while(isdigit(ch))
                {
                    if(index<(int)sizeof(buffer)-1)
                        buffer[index++]=(char)ch;

                    ch=fgetc(fp);
                    col++;
                }
            }

            if(ch=='e' || ch=='E')
            {
                is_float=1;

                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                ch=fgetc(fp);
                col++;

                if(ch=='+' || ch=='-')
                {
                    if(index<(int)sizeof(buffer)-1)
                        buffer[index++]=(char)ch;

                    ch=fgetc(fp);
                    col++;
                }

                while(isdigit(ch))
                {
                    if(index<(int)sizeof(buffer)-1)
                        buffer[index++]=(char)ch;

                    ch=fgetc(fp);
                    col++;
                }
            }

            if(ch=='f' || ch=='F')
            {
                is_float=1;

                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                ch=fgetc(fp);
                col++;
            }

            buffer[index]='\0';


            if(ch!=EOF)
            {
                ungetc(ch, fp);
                col--;
            }


            if(is_float)
                print_token(FLOAT, buffer, line, start);
            else
                print_token(INTEGER, buffer, line, start);

            continue;
        }

        if(ch=='/')
        {
            int start=col;

            next=fgetc(fp);

            if(next=='/')
            {
                col+=2;

                while((ch=fgetc(fp)) != EOF)
                {
                    if(ch=='\n')
                    {
                        line++;
                        col=1;
                        break;
                    }
                    col++;
                }
                continue;
            }
            else if(next=='*')
            {
                col+=2;

                int closed=0;

                while((ch=fgetc(fp)) != EOF)
                {
                    if(ch=='\n')
                    {
                        line++;
                        col=1;
                    }
                    else
                        col++;

                    if(ch=='*')
                    {
                        next=fgetc(fp);

                        if(next=='/')
                        {
                            col++;
                            closed=1;
                            break;
                        }

                        if (next != EOF)
                            ungetc(next, fp);
                    }
                }

                if (!closed)
                {
                    printf("ERROR: Unterminated comment at Line %d\n", line);

                    fclose(fp);
                    return l_failure;
                }

                continue;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(DIVISION, "/", line, start);
                col++;
                continue;
            }
        }

        if(ch=='"')
        {
            int start_line=line;
            int start=col;

            index=0;
            buffer[index++] = '"';

            col++;
            while((ch=fgetc(fp)) != EOF)
            {
                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;
                col++;

                if(ch=='\\')
                {
                    next=fgetc(fp);

                    if(next==EOF)
                        break;

                    if(index<(int)sizeof(buffer)-1)
                        buffer[index++]=(char)next;
                    col++;
                    continue;
                }

                if(ch=='"')
                    break;

                if(ch=='\n')
                {
                    line++;
                    col=1;
                }
            }

            buffer[index]='\0';


            if(ch!='"')
            {
                printf("ERROR: Unterminated string at Line %d Col %d\n", start_line, start);
                fclose(fp);
                return l_failure;
            }

            print_token(STRING, buffer, start_line, start);
            continue;
        }

        if(ch=='\'')
        {
            int start_line=line;
            int start=col;

            index = 0;
            buffer[index++] = '\'';
            col++;

            while((ch=fgetc(fp)) != EOF)
            {
                if(index<(int)sizeof(buffer)-1)
                    buffer[index++]=(char)ch;

                col++;

                if(ch=='\\')
                {
                    next=fgetc(fp);

                    if(next == EOF)
                        break;

                    if(index<(int)sizeof(buffer)-1)
                        buffer[index++]=(char)next;

                    col++;
                    continue;
                }

                if(ch=='\'')
                    break;

                if(ch=='\n')
                {
                    line++;
                    col = 1;
                    break;
                }
            }

            buffer[index] = '\0';
            if (ch != '\'')
            {
                printf("ERROR: Unterminated character at Line %d Col %d\n", start_line, start);
                fclose(fp);
                return l_failure;
            }

            print_token(CHARACTER, buffer, start_line, start);
            continue;
        }

        if(ch=='#')
        {
            int start=col;
            index=0;

            buffer[index++]=ch;
            col++;

            while((ch=fgetc(fp)) != EOF && (ch==' ' || ch=='\t'))
            {
                if (index<sizeof(buffer)-1)
                    buffer[index++]=ch;
                col++;
            }

            while(isalpha(ch))
            {
                if(index<sizeof(buffer)-1)
                    buffer[index++]=ch;
                col++;
                ch=fgetc(fp);
            }

            if(strncmp(buffer, "#include", 8)==0)
            {
                while(ch != EOF && ch != '\n')
                {
                    if(index<sizeof(buffer)-1)
                        buffer[index++]=ch;
                    col++;
                    ch = fgetc(fp);

                    if(buffer[index-1]=='>')
                        break;
                }
                buffer[index] = '\0';

                print_token(PRE_INCLUDE, buffer, line, start);

                if(ch != EOF && ch != '\n')
                {
                    ungetc(ch, fp);
                    col--;
                }
                continue;
            }

            if(strncmp(buffer, "#define", 7)==0)
            {
                buffer[index]='\0';

                print_token(PRE_DEFINE, buffer, line, start);
                if(ch != EOF)
                {
                    ungetc(ch, fp);
                    col--;
                }
                continue;
            }
            buffer[index] = '\0';
            print_token(IDENTIFIER, buffer, line, start);

            if(ch != EOF)
            {
                ungetc(ch, fp);
                col--;
            }
            continue;
        }

        if(ch=='+')
        {
            int start=col;

            next=fgetc(fp);

            if(next=='+')
            {
                print_token(INCREMENT, "++", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(PLUS, "+", line, start);
                col++;
            }
            continue;
        }

        if(ch=='-')
        {
            int start=col;
            next=fgetc(fp);

            if(next=='-')
            {
                print_token(DECREMENT, "--", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(MINUS, "-", line, start);
                col++;
            }
            continue;
        }

        if(ch=='=')
        {
            int start=col;

            next=fgetc(fp);

            if(next=='=')
            {
                print_token(EQUAL, "==", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(ASSIGN, "=", line, start);
                col++;
            }
            continue;
        }

        if(ch=='!')
        {
            int start=col;
            next=fgetc(fp);

            if(next=='=')
            {
                print_token(NOT_EQUAL, "!=", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(LOGICAL_NOT, "!", line, start);
                col++;
            }
            continue;
        }

        if(ch=='<')
        {
            int start=col;
            next=fgetc(fp);

            if(next=='=')
            {
                print_token(LESS_EQUAL, "<=", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(LESS, "<", line, start);
                col++;
            }
            continue;
        }

        if(ch=='>')
        {
            int start=col;
            next=fgetc(fp);

            if(next=='=')
            {
                print_token(GREATER_EQUAL, ">=", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(GREATER, ">", line, start);
                col++;
            }
            continue;
        }

        if(ch=='&')
        {
            int start=col;
            next=fgetc(fp);

            if(next=='&')
            {
                print_token(LOGICAL_AND, "&&", line, start);
                col+=2;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, fp);

                print_token(BITWISE_AND, "&", line, start);
                col++;
            }
            continue;
        }


        if(ch=='|')
        {
            int start=col;

            next=fgetc(fp);

            if(next=='|')
            {
                print_token(LOGICAL_OR, "||", line, start);
                col+=2;
            }
            else
            {
                if(next!=EOF)
                    ungetc(next, fp);

                print_token(BITWISE_OR, "|", line, start);
                col++;
            }
            continue;
        }

        switch (ch)
        {
            case '*':
            print_token(MULTIPLICATION, "*", line, col);
            break;

            case '%':
            print_token(MODULO, "%", line, col);;
            break;

            case '^':
            print_token(BITWISE_XOR, "^", line, col);;
            break;

            case '(':
            print_token(LPAREN, "(", line, col);;
            break;

            case ')':
            print_token(RPAREN, ")", line, col);;
            break;

            case '{':
            print_token(LBRACE, "{", line, col);;
            break;

            case '}':
            print_token(RBRACE, "}", line, col);;
            break;

            case '[':
            print_token(LBRACKET, "[", line, col);;
            break;

            case ']':
            print_token(RBRACKET, "]", line, col);;
            break;

            case ';':
            print_token(SEMICOLON, ";", line, col);
            break;

            case ',':
            print_token(COMMA, ",", line, col);;
            break;

            default:
            printf("LEXICAL ERROR: invalid character '%c' at line %d, column %d\n", ch, line, col);
            fclose(fp);

            return l_failure;
        }
    }

    print_token(TOKEN_EOF, "EOF", line, col);
    printf("===============================================================\n");

    fclose(fp);

    return l_success;
}









// #include "my_lexical_analyzer.h"

// int is_keyword(const char *str)
// {
//     const char *keywords[] =
//     {
//         "int",
//         "char",
//         "double",
//         "float",
//         "void",
//         "for",
//         "while",
//         "do",
//         "goto",
//         "continue",
//         "break",
//         "switch",
//         "case",
//         "default",
//         "return",
//         "const",
//         "volatile",
//         "enum",
//         "struct",
//         "union",
//         "typedef",
//         "extern",
//         "static",
//         "if",
//         "else",
//         "auto",
//         "register",
//         "long",
//         "signed",
//         "unsigned",
//         "short",
//         "sizeof"
//     };

//     for(int i=0; i<32; i++)
//         if(strcmp(keywords[i], str)==0)
//             return 1;

//     return 0;
// }

// const char *token_name(TokenType type)
// {
//     switch (type)
//     {
//         case KEYWORD:        return "KEYWORD";
//         case IDENTIFIER:     return "IDENTIFIER";
//         case INTEGER:        return "INTEGER";
//         case FLOAT:          return "FLOAT";

//         case PLUS:           return "PLUS";
//         case MINUS:          return "MINUS";
//         case DIVISION:       return "DIVISION";
//         case MULTIPLICATION: return "MULTIPLICATION";
//         case MODULO:         return "MODULO";

//         case ASSIGN:         return "ASSIGN";
//         case EQUAL:          return "EQUAL";
//         case NOT_EQUAL:      return "NOT_EQUAL";

//         case LESS:           return "LESS";
//         case GREATER:        return "GREATER";
//         case LESS_EQUAL:     return "LESS_EQUAL";
//         case GREATER_EQUAL:  return "GREATER_EQUAL";

//         case INCREMENT:      return "INCREMENT";
//         case DECREMENT:      return "DECREMENT";

//         case LOGICAL_AND:    return "LOGICAL_AND";
//         case LOGICAL_OR:     return "LOGICAL_OR";
//         case LOGICAL_NOT:    return "LOGICAL_NOT";

//         case BITWISE_AND:    return "BITWISE_AND";
//         case BITWISE_OR:     return "BITWISE_OR";
//         case BITWISE_XOR:    return "BITWISE_XOR";

//         case LPAREN:         return "LPAREN";
//         case RPAREN:         return "RPAREN";

//         case LBRACE:         return "LBRACE";
//         case RBRACE:         return "RBRACE";

//         case LBRACKET:       return "LBRACKET";
//         case RBRACKET:       return "RBRACKET";

//         case SEMICOLON:      return "SEMICOLON";
//         case COMMA:          return "COMMA";

//         case PRE_INCLUDE:    return "PREPROCESSOR INCLUDE";
//         case PRE_DEFINE:     return "PREPROCESSOR DEFINE";
              
//         case STRING:         return "STRING";
//         case CHARACTER:      return "CHARACTER";
//         case TOKEN_EOF:      return "EOF";

//         default:             return "UNKNOWN";
//     }
// }


// void print_token(TokenType type, const char *str, int line, int col)
// {
//     printf("%-20s %-20s %-4d %-4d\n", token_name(type), str, line, col);
// }

// void print_word(char *buffer, int line, int col)
// {
//     if(is_keyword(buffer))
//         printf("%-24s %-20s %-4d %-4d\n", "KEYWORD", buffer, line, col);
//     else
//         printf("%-24s %-20s %-4d %-4d\n", "IDENTIFIER", buffer, line, col);
// }

// Status do_analysis(const char *filename)
// {
//     FILE *fptr = fopen(filename, "r");

//     if(fptr==NULL)
//     {
//         printf("Could't open file \"%s\"\n", filename);
//         return l_failure;
//     }

//     printf("\n");
//     char buffer[100];
//     int line=1, col=0, indx=0, ch;

//     while((ch=fgetc(fptr))!=EOF)
//     {
//         col++;

//         // if(ch == '#')
//         // {
//         //     int start_col = col;

//         //     indx = 0;
//         //     buffer[indx++] = ch;

//         //     while((ch = fgetc(fptr)) != EOF)
//         //     {
//         //         col++;

//         //         if(ch == '\n')
//         //         {
//         //             ungetc(ch, fptr);
//         //             break;
//         //         }

//         //         if(indx < 99)
//         //             buffer[indx++] = ch;
//         //         else
//         //         {
//         //             printf("Error: preprocessor directive too long at line %d, column %d\n",
//         //                 line, col);

//         //             fclose(fptr);
//         //             return l_failure;
//         //         }
//         //     }

//         //     buffer[indx] = '\0';

//         //     // char directive[20];
//         //     // int i = 1;

//         //     // while(buffer[i] == ' ' || buffer[i] == '\t')
//         //     //     i++;

//         //     // int j = 0;

//         //     // while(buffer[i] != ' ' &&
//         //     //     buffer[i] != '\0' &&
//         //     //     j < 19)
//         //     // {
//         //     //     directive[j++] = buffer[i++];
//         //     // }

//         //     // directive[j] = '\0';

//         //     if(strstr(buffer, "include") == 0)
//         //     {
//         //         printf("\nbuffer - %s\ndirective - \n", buffer);
//         //         print_token(PRE_INCLUDE, buffer, line, start_col);
//         //     }
//         //     else if(strstr(buffer, "define") == 0)
//         //     {
//         //         print_token(PRE_DEFINE, buffer, line, start_col);
//         //     }
//         //     else
//         //     {
//         //         printf("LEXICAL ERROR: unknown preprocessor directive '' "
//         //             "at line %d, column %d\n",
//         //              line, start_col);

//         //         fclose(fptr);
//         //         return l_failure;
//         //     }

//         //     indx = 0;
//         //     break;
//         // }

//         if(isspace(ch))
//         {
//             if(indx>0)
//             {
//                 buffer[indx]='\0';
//                 if(is_keyword(buffer))
//                     print_token(KEYWORD, buffer, line, col);
//                 else
//                     print_token(IDENTIFIER, buffer, line, col);

//                 indx=0;
//             }

//             if(ch=='\n')
//             {
//                 line++, col=0;
//             }
//             continue;
//         }

//         if(isalpha(ch) || ch=='_')
//         {
//             if(indx<99)
//                 buffer[indx++]=ch;
//             else
//             {
//                 printf("Error: identifier too long at line %d, column %d\n", line, col);
//                 fclose(fptr);
//                 return l_failure;
//             }

//             while((ch=fgetc(fptr))!=EOF)
//             {
//                 if(isalnum(ch) || ch=='_')
//                 {
//                     col++;
//                     if(indx<99)
//                         buffer[indx++]=ch;
//                     else
//                     {
//                         printf("Error: identifier too long at line %d, column %d\n", line, col);
//                         fclose(fptr);
//                         return l_failure;
//                     }
//                 }
//                 else
//                 {
//                     ungetc(ch, fptr);
//                     break;
//                 }
//             }

//             buffer[indx]='\0';
//             print_token(is_keyword(buffer)?KEYWORD : IDENTIFIER, buffer, line, col-indx+1);

//             indx=0;
//             continue;
//         }

//         if(isdigit(ch))
//         {
//             int is_float=0;
//             if(indx<99)
//                 buffer[indx++]=ch;
//             else
//             {
//                 printf("Error: identifier too long at line %d, column %d\n", line, col);
//                 fclose(fptr);
//                 return l_failure;
//             }

//             while((ch=fgetc(fptr))!=EOF)
//             {
//                 col++;
//                 if(isdigit(ch))
//                 {
//                     if(indx<99)
//                         buffer[indx++]=ch;
//                     else
//                     {
//                         printf("Error: identifier too long at line %d, column %d\n", line, col);
//                         fclose(fptr);
//                         return l_failure;
//                     }
//                 }
//                 else if(ch=='.' && !is_float)
//                 {
//                     is_float=1;
                    
//                     if(indx<99)
//                         buffer[indx++]=ch;
//                     else
//                     {
//                         printf("Error: identifier too long at line %d, column %d\n", line, col);
//                         fclose(fptr);
//                         return l_failure;
//                     }
//                 }
//                 else
//                 {
//                     ungetc(ch, fptr);
//                     col--;
//                     break;
//                 }
//             }
//             buffer[indx]='\0';

//             print_token(is_float?FLOAT:INTEGER, buffer, line, col-indx+1);
//             indx=0;
//             continue;
//         }

//         if(ch=='"')
//         {
//             indx=0;
//             int closed=0;

//             if(indx<99)
//                 buffer[indx++]=ch;
//             else
//             {
//                 printf("Error: identifier too long at line %d, column %d\n", line, col);
//                 fclose(fptr);
//                 return l_failure;
//             }

//             while((ch=fgetc(fptr))!=EOF)
//             {
//                 col++;
//                 if(indx<99)
//                         buffer[indx++]=ch;
//                 else
//                 {
//                     printf("Error: identifier too long at line %d, column %d\n", line, col);
//                     fclose(fptr);
//                     return l_failure;
//                 }

//                 if(ch=='"')
//                 {
//                     closed=1;
//                     break;
//                 }
//                 if(ch=='\n')
//                 {
//                     line++, col=0;
//                 }
//             }
//             if(!closed)
//             {
//                 printf("Error: unterminated string at line %d\n", line);
//                 fclose(fptr);
//                 return l_failure;
//             }
//             buffer[indx]='\0';
//             print_token(STRING, buffer, line, col-indx+1);
//             indx=0;
//             continue;
//         }

//         if(ch=='\'')
//         {
//             indx=0;
//             buffer[indx++]='\'';
//             int closed=0;

//             while((ch=fgetc(fptr))!=EOF)
//             {
//                 col++;
//                 if(indx<99)
//                     buffer[indx++]=ch;
//                 if(ch=='\'' && !closed)
//                 {
//                     closed=1;
//                     break;
//                 }
//                 else if(ch=='\n')
//                     line++, col=0;
//             }
//             if(!closed)
//             {
//                 printf("Error: unterminated character literal at line %d\n", line);
//                 fclose(fptr);
//                 return l_failure;
//             }

//             buffer[indx]='\0';
//             print_token(CHARACTER, buffer, line, col-indx+1);
//             indx=0;
//             continue;
//         }

//         if(ch=='=')
//         {
//             int next=fgetc(fptr);
//             if(next=='=')
//             {
//                 col++;
//                 print_token(EQUAL, "==", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(ASSIGN, "=", line, col);
//             }
//             continue;
//         }

//         if(ch=='|')
//         {
//             int next=getc(fptr);
//             if(next=='|')
//             {
//                 col++;
//                 print_token(LOGICAL_OR, "||", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(BITWISE_OR, "|", line, col);
//             }
//             continue;
//         }

//         if(ch=='&')
//         {
//             int next=getc(fptr);
//             if(next=='&')
//             {
//                 col++;
//                 print_token(LOGICAL_AND, "&&", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(BITWISE_AND, "&", line, col);
//             }
//             continue;
//         }

//         if(ch=='!')
//         {
//             int next=fgetc(fptr);
//             if(next=='=')
//             {
//                 col++;
//                 print_token(NOT_EQUAL, "!=", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(LOGICAL_NOT, "!", line, col);
//             }
//             continue;
//         }

//         if(ch=='<')
//         {
//             int next=fgetc(fptr);
//             if(next=='=')
//             {
//                 col++;
//                 print_token(LESS_EQUAL, "<=", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(LESS, "<", line, col);
//             }
//             continue;
//         }

//         if(ch=='>')
//         {
//             int next=fgetc(fptr);
//             if(next=='=')
//             {
//                 col++;
//                 print_token(GREATER_EQUAL, ">=", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(GREATER, ">", line, col);
//             }
//             continue;
//         }

//         if(ch=='+')
//         {
//             int next=fgetc(fptr);
//             if(next=='+')
//             {
//                 col++;
//                 print_token(INCREMENT, "++", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(PLUS, "+", line, col);
//             }
//             continue;
//         }

//         if(ch=='-')
//         {
//             int next=fgetc(fptr);
//             if(next=='-')
//             {
//                 col++;
//                 print_token(DECREMENT, "--", line, col-1);
//             }
//             else
//             {
//                 if(next!=EOF)
//                     ungetc(next, fptr);
//                 print_token(MINUS, "-", line, col);
//             }
//             continue;
//         }

//         switch (ch)
//         {
//             case '*':
//             print_token(MULTIPLICATION, "*", line, col);
//             break;

//             case '/':
//             print_token(DIVISION, "/", line, col);;
//             break;

//             case '%':
//             print_token(MODULO, "%", line, col);;
//             break;

//             case '^':
//             print_token(BITWISE_XOR, "^", line, col);;
//             break;

//             case '(':
//             print_token(LPAREN, "(", line, col);;
//             break;

//             case ')':
//             print_token(RPAREN, ")", line, col);;
//             break;

//             case '{':
//             print_token(LBRACE, "{", line, col);;
//             break;

//             case '}':
//             print_token(RBRACE, "}", line, col);;
//             break;

//             case '[':
//             print_token(LBRACKET, "[", line, col);;
//             break;

//             case ']':
//             print_token(RBRACKET, "]", line, col);;
//             break;

//             case ';':
//             print_token(SEMICOLON, ";", line, col);
//             break;

//             case ',':
//             print_token(COMMA, ",", line, col);;
//             break;

//             default:
//             printf("LEXICAL ERROR: invalid character '%c' at line %d, column %d\n", ch, line, col);
//             fclose(fptr);

//             return l_failure;
//         }
//     }
//     print_token(TOKEN_EOF, "EOF", line, col + 1);
//     fclose(fptr);

//     return l_success;
// }
