#include "my_lexical_analyzer.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <file.c>\n", argv[0]);
        return 1;
    }

    size_t len = strlen(argv[1]);

    if (len < 3 || strcmp(argv[1] + len - 2, ".c") != 0)
    {
        printf("Please enter a .c file\n");
        return 1;
    }

    if (do_analysis(argv[1]) == l_failure)
    {
        printf("Lexical Analysis failed.\n");
        return 1;
    }

    return 0;
}