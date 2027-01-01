#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *defangIPaddr(char *address);

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "line %d: %s\n", __LINE__, #condition); \
    exit(EXIT_FAILURE); \
} } while (0)

static void expect(const char *input, const char *expected)
{
    char *copy = malloc(strlen(input) + 1);
    CHECK(copy != NULL);
    strcpy(copy, input);

    char *actual = defangIPaddr(copy);
    CHECK(actual != NULL);
    CHECK(strcmp(actual, expected) == 0);
    CHECK(strcmp(copy, input) == 0);
    free(actual);
    free(copy);
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (strcmp(argv[1], "examples") == 0) {
        expect("1.1.1.1", "1[.]1[.]1[.]1");
        expect("255.100.50.0", "255[.]100[.]50[.]0");
    } else if (strcmp(argv[1], "edges") == 0) {
        expect("0.0.0.0", "0[.]0[.]0[.]0");
        expect("192.168.0.1", "192[.]168[.]0[.]1");
        expect("10.0.0.255", "10[.]0[.]0[.]255");
    } else if (strcmp(argv[1], "literals") == 0) {
        expect("", "");
        expect("localhost", "localhost");
        expect("1..2", "1[.][.]2");
    } else {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
