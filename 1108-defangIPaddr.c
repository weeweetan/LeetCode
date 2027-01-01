//
// Created by 11135 on 2019/10/6.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * defangIPaddr(char * address){
    size_t len = strlen(address);
    size_t dots = 0;
    for (size_t i = 0; i < len; ++i) {
        if (address[i] == '.') {
            ++dots;
        }
    }

    /* 每个 '.' 替换为 "[.]"：额外 2 字节，末尾再留零字节 */
    char *result = (char *) malloc(len + dots * 2 + 1);
    if (result == NULL) {
        return NULL;
    }

    size_t total = 0;
    for (size_t i = 0; i < len; ++i) {
        if (address[i] == '.') {
            memcpy(result + total, "[.]", 3);
            total += 3;
        } else {
            result[total++] = address[i];
        }
    }
    result[total] = '\0';

    return result;
}

#ifndef LEETCODE_NO_DEMO
int main(void)
{
    char temp[] = {"1.1.1.1"};
    char *result = defangIPaddr(temp);
    if (result == NULL) {
        return EXIT_FAILURE;
    }
    printf("%s\n", result);
    free(result);
    return EXIT_SUCCESS;
}
#endif
