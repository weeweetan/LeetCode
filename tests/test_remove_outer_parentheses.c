#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *removeOuterParentheses(char *input);

static void expect(char *input, const char *expected)
{
    char *actual = removeOuterParentheses(input);
    if (actual == NULL || strcmp(actual, expected) != 0) {
        fprintf(stderr, "removeOuterParentheses(\"%s\"): expected \"%s\", got \"%s\"\n",
                input, expected, actual == NULL ? "(null)" : actual);
        free(actual);
        exit(EXIT_FAILURE);
    }
    free(actual);
}

int main(void)
{
    char primitives[] = "(()())(())(()(()))";
    char nested[] = "(((())))";
    char mixed[] = "()(())()";
    char pairs[] = "()()()";
    char empty[] = "";

    expect(primitives, "()()()()(())");
    expect(nested, "((()))");
    expect(mixed, "()");
    expect(pairs, "");
    expect(empty, "");
    return EXIT_SUCCESS;
}
