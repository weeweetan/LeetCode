//
// Created by 11135 on 2020/5/8.
//

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char * removeOuterParentheses(char * S) {
    size_t len = strlen(S);
    size_t depth = 0;
    size_t written = 0;
    char *result = malloc(len + 1);
    if (result == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < len; i++) {
        if (S[i] == ')') --depth;
        if (depth > 0) {
            result[written++] = S[i];
        }
        if (S[i] == '(') ++depth;
    }

    result[written] = '\0';
    return result;
}

#ifndef LEETCODE_NO_DEMO
int main(void)
{
    char input[] = "(()())(())";
    char *result = removeOuterParentheses(input);
    if (result == NULL) {
        return EXIT_FAILURE;
    }
    printf("%s\n", result);
    free(result);
    return EXIT_SUCCESS;
}
#endif
