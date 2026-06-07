
#include <readline/readline.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


char **lex(char *input) {
    size_t size = 5;
    char **strings = malloc(size * sizeof(char *));

    int n = 0;
    int i = 0;
    int j = 0;
    char c;
    while ((c = input[i++]) != '\0') {
        switch (c) {
        case '(':
            strings[n++] = "(";
            j = i;
            break;
        case ')':
            if (i-1 > j) {
                char *word = malloc((i - j) * sizeof(char));
                if (word == NULL) {
                    exit(1);
                }

                memcpy(word, input + j, i - j);
                word[i - j - 1] = '\0';
                strings[n++] = word;
                j = i;
            }
            strings[n++] = ")";
            j = i;
            break;
        case ' ': {
            if (i-1 > j) {
                char *word = malloc((i - j) * sizeof(char));
                if (word == NULL) {
                    exit(1);
                }

                memcpy(word, input + j, i - j);
                word[i - j - 1] = '\0';
                strings[n++] = word;
                j = i;
                break;
            }
        }
        }

        // In some cases n is incremented by 2 in one pass of the loop so we reallocate if it is
        // within two of the size of the array.
        if (n >= size - 2) {
            printf("c = %c, i = %d, size = %lu, reallocating\n", c, i, size);
            size *= 2;
            strings = realloc(strings, size * sizeof(char *));
        }
    }
    strings[n] = NULL;

    return strings;
}

void print_string_array(char **arr) {
    char *s;
    printf("[");
    if (arr[0] != NULL) {
        printf("\"%s\"", arr[0]);
    }

    int i = 1;
    while ((s = arr[i++]) != NULL) {
        printf(", \"%s\"", s);
    }
    printf("]\n");
}

int main() {
    char *input;

    /* print_string_array(lex("(() hello world)")); */
    while ((input = readline(">> ")) != NULL) {
        printf("%s\n", input);

        char **arr = lex(input);

        print_string_array(arr);
        free(input);
    }
}
