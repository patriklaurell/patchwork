
#include <readline/readline.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum { NIL, SYMBOL, LITERAL_INT, LPAREN, RPAREN } TokenType;

typedef struct Expr Expr;
struct Expr {
    Expr *left;
    Expr *right;
};

typedef struct {
    TokenType type;
    union {
        int value;
        char *symbol;
    };
} Token;

Token *make_int_token(int value) {
    Token *t = malloc(sizeof(Token));
    if (t == NULL) {
        printf("Failed to malloc\n");
        exit(1);
    }

    t->type = LITERAL_INT;
    t->value = value;

    return t;
}

Token *make_symbol_token(char *symbol) {
    Token *t = malloc(sizeof(Token));
    if (t == NULL) {
        printf("Failed to malloc\n");
        exit(1);
    }

    t->type = SYMBOL;
    t->symbol = symbol;

    return t;
}

Token *make_paren_token(TokenType type) {
    Token *t = malloc(sizeof(Token));
    if (t == NULL) {
        printf("Failed to malloc\n");
        exit(1);
    }

    if (type != RPAREN && type != LPAREN) {
        printf("Cant create paren from non-paren token type");
        exit(1);
    }

    t->type = type;

    return t;
}

int *str_to_int(char *s) {
    int *result = malloc(sizeof(int));
    *result = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return NULL;
        }
        *result = (*result) * 10 + (s[i] - '0');
    }

    return result;
}

Token **tokenize(char **strings) {
    int size = 5;
    Token **tokens = malloc(size * sizeof(Token *));

    int n = 0;
    int* val;
    char *s;
    for (int i = 0; (s = strings[i]) != NULL; i++) {
        if (strcmp(s, "(") == 0) {
            tokens[n++] = make_paren_token(LPAREN);
        } else if (strcmp(s, ")") == 0) {
            tokens[n++] = make_paren_token(RPAREN);
        } else if (strcmp(s, "+") == 0) {
            tokens[n++] = make_symbol_token("+");
        } else if ((val = str_to_int(s)) != NULL) {
            tokens[n++] = make_int_token(*val);
        } else {
            tokens[n++] = make_symbol_token(s);
        }

        if (n >= size - 1) {
            size *= 2;
            tokens = realloc(tokens, size * sizeof(Token *));
        }
    }

    tokens[n] = NULL;

    return tokens;
}

void print_token(Token *token) {
    switch (token->type) {
    case NIL:
        printf("{type: NIL}\n");
        break;
    case SYMBOL:
        printf("{type: SYMBOL, symbol: %s}\n", token->symbol);
        break;
    case LITERAL_INT:
        printf("{type: LITERAL_INT, value: %d}\n", token->value);
        break;
    case LPAREN:
        printf("{type: LPAREN}\n");
        break;
    case RPAREN:
        printf("{type: RPAREN}\n");
        break;
    }
}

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
            if (i - 1 > j) {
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
            if (i - 1 > j) {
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

        // In some cases n is incremented by 2 in one pass of the loop so we
        // reallocate if it is within two of the size of the array.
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

    printf("%d\n", *str_to_int("123"));

    /* print_string_array(lex("(() hello world)")); */
    while ((input = readline(">> ")) != NULL) {
        printf("%s\n", input);

        char **arr = lex(input);

        print_string_array(arr);

        Token **tokens = tokenize(arr);

        for (int i = 0; tokens[i] != NULL; i++)
            print_token(tokens[i]);

        free(input);
    }
}
