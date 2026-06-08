
#include <assert.h>
#include <readline/readline.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *key;
    void *value;
} MapItem;

typedef struct {
    MapItem *items;
    size_t size;
} HashMap;

void *get(HashMap *map, char *key) {}

typedef enum { NIL, SYMBOL, INT, LPAREN, RPAREN } TokenType;

typedef struct {
    TokenType type;
    union {
        int value;
        char *symbol;
    };
} Token;

typedef struct Expr Expr;

typedef enum {
    NIL_NODE,
    INT_NODE,
    PAIR_NODE,
    SYMBOL_NODE,
} ASTNodeType;

typedef struct {
    ASTNodeType type;
    union {
        int value;
        char *symbol;
        Expr *expr;
    };
} ASTNode;

struct Expr {
    ASTNode *left;
    ASTNode *right;
};

typedef struct {
    Token **token_stream;
    int i;
} Parser;

Parser *make_parser(Token **tokens) {
    Parser *parser = malloc(sizeof(Parser));
    parser->token_stream = tokens;
    parser->i = 0;

    return parser;
}

char *token_type_to_str(TokenType type) {
    char *s = malloc(7 * sizeof(char));
    switch (type) {
    case NIL:
        sprintf(s, "NIL");
        break;
    case SYMBOL:
        sprintf(s, "SYMBOL");
        break;
    case INT:
        sprintf(s, "INT");
        break;
    case LPAREN:
        sprintf(s, "LPAREN");
        break;
    case RPAREN:
        sprintf(s, "RPAREN");
        break;
    }
    return s;
}

Token *peek(Parser *p) { return p->token_stream[p->i]; }

Token *next(Parser *p) { return p->token_stream[p->i++]; }

void consume_expected(Parser *p, TokenType type) {
    Token *token = next(p);
    if (token == NULL || token->type != type) {
        printf("unexpected token, expected %s\n", token_type_to_str(type));
        exit(1);
    }
}

ASTNode *make_nil() {
    ASTNode *nil_node = malloc(sizeof(ASTNode));
    nil_node->type = NIL_NODE;

    return nil_node;
}

ASTNode *make_pair(ASTNode *left, ASTNode *right) {
    Expr *expr = malloc(sizeof(Expr));
    expr->left = left;
    expr->right = right;

    ASTNode *pair = malloc(sizeof(ASTNode));
    pair->type = PAIR_NODE;
    pair->expr = expr;

    return pair;
}

ASTNode *parse_expr(Parser *p);

ASTNode *parse_list(Parser *p) {
    ASTNode *left = parse_expr(p);
    ASTNode *right;
    Token *peek_token = peek(p);
    if (peek_token == NULL) {
        printf("Unexpected NULL token. Missing ')'");
    }

    if (peek_token->type == RPAREN) {
        // should not make nil on peek. then we skip last element. maybe
        // parse_expr?
        right = parse_expr(p);
    } else {
        right = parse_list(p);
    }

    return make_pair(left, right);
}

ASTNode *parse_expr(Parser *p) {
    Token *token;
    ASTNode *node;
    while ((token = next(p)) != NULL) {
        switch (token->type) {
        case NIL:
            return make_nil();
            break;
        case SYMBOL:
            node = malloc(sizeof(ASTNode));
            node->type = SYMBOL_NODE;
            node->symbol = token->symbol;
            return node;
            break;
        case INT:
            node = malloc(sizeof(ASTNode));
            node->type = INT_NODE;
            node->value = token->value;
            return node;
            break;
        case LPAREN:
            return parse_list(p);
            break;
        case RPAREN:
            return make_nil();
            break;
        }
    }

    return node;
}

ASTNode *eval(ASTNode *root);

char *ast_node_type_to_str(ASTNodeType type);

ASTNode *sum(ASTNode *args) {
    int res = 0;

    for (int i=0; args[i].type != NIL_NODE; i++) {
        if (args->type != INT_NODE) {
            printf("Unexpected type '%s' in sum. Expected 'INT'\n", ast_node_type_to_str(args->type));
            exit(1);
        }

        res += args[i].value;
    }

    printf("value heheheh = %d\n", res);

    ASTNode *result = malloc(sizeof(ASTNode));
    result->type = INT_NODE;
    result->value = res;

    return result;
}

ASTNode *apply(ASTNode *symbol, ASTNode *args) {
    if (symbol->type != SYMBOL_NODE) {
        printf("Unexpected node type '%s' in apply. Expected 'SYMBOL'\n",
               ast_node_type_to_str(symbol->type));
        exit(1);
    }

    int i = 0;
    int size = 5;
    ASTNode* evaled_args = malloc(size * sizeof(ASTNode));
    while (args->type == PAIR_NODE) {
        evaled_args[i++] = *eval(args->expr->left);

        if (i >= size-2) {
            size *= 2;
            evaled_args = realloc(evaled_args, size * sizeof(ASTNode));
        }

        args = args->expr->right;
    }
    evaled_args[i].type = NIL_NODE;

    if (strcmp(symbol->symbol, "+") == 0) {
        return sum(evaled_args);
    } else {
        printf("'%s' is not a function", symbol->symbol);
        exit(1);
    }
}

// TODO: add env arg
ASTNode *eval(ASTNode *root) {
    switch (root->type) {

    case NIL_NODE:
        return root;
        break;
    case INT_NODE:
        return root;
        break;
    case PAIR_NODE:
        return apply(root->expr->left, root->expr->right);
        break;
    case SYMBOL_NODE:
        return root;
        break;
    }
}

char *ast_node_type_to_str(ASTNodeType type) {
    char *s = malloc(10 * sizeof(char));

    switch (type) {
    case NIL_NODE:
        sprintf(s, "NIL");
        break;
    case INT_NODE:
        sprintf(s, "INT");
        break;
    case PAIR_NODE:
        sprintf(s, "PAIR");
        break;
    case SYMBOL_NODE:
        sprintf(s, "SYMBOL");
        break;
    }

    return s;
}

char *ast_node_to_str(ASTNode *node) {
    char *s;
    switch (node->type) {
    case INT_NODE: {
        s = malloc(50 * sizeof(char));
        sprintf(s, "{ \"node_type\": \"Int\", \"value\": %d }", node->value);
    } break;
    case SYMBOL_NODE: {
        s = malloc(50 * sizeof(char));
        sprintf(s, "{ \"node_type\": \"Symbol\", \"symbol\": \"%s\" }",
                node->symbol);
    } break;
    case PAIR_NODE: {
        char *left = ast_node_to_str(node->expr->left);
        char *right = ast_node_to_str(node->expr->right);
        int len = strlen(left) + strlen(right) + 50;
        s = malloc(len * sizeof(char));
        sprintf(s, "{ \"node_type\": \"Pair\", \"left\": %s, \"right\": %s }",
                left, right);
    } break;
    case NIL_NODE: {
        s = malloc(40 * sizeof(char));
        sprintf(s, "{ \"node_type\": \"Nil\" }");
    } break;
    }

    return s;
}

Token *make_int_token(int value) {
    Token *t = malloc(sizeof(Token));
    if (t == NULL) {
        printf("Failed to malloc\n");
        exit(1);
    }

    t->type = INT;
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
    int *val;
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
        printf("{type: %s}\n", token_type_to_str(token->type));
        break;
    case SYMBOL:
        printf("{type: %s, symbol: %s}\n", token_type_to_str(token->type),
               token->symbol);
        break;
    case INT:
        printf("{type: %s, value: %d}\n", token_type_to_str(token->type),
               token->value);
        break;
    case LPAREN:
        printf("{type: %s}\n", token_type_to_str(token->type));
        break;
    case RPAREN:
        printf("{type: %s}\n", token_type_to_str(token->type));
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

void repl_print_ast_node(ASTNode *node) {
    switch (node->type) {

    case NIL_NODE:
        printf("%s\n", ast_node_to_str(node));
        break;
    case INT_NODE:
        printf("%d\n", node->value);
        break;
    case PAIR_NODE:
        printf("%s\n", ast_node_to_str(node));
        break;
    case SYMBOL_NODE:
        printf("%s\n", ast_node_to_str(node));
        break;
    }
}

int main(int argc, char **argv) {
    if (strcmp(argv[1], "-i") == 0) {
        char *input;
        while ((input = readline(">> ")) != NULL) {
            char **lexed = lex(input);
            Token **tokens = tokenize(lexed);

            Parser *p = make_parser(tokens);
            ASTNode *node = parse_expr(p);
            /* char *s = ast_node_to_str(node); */

            ASTNode *res = eval(node);

            repl_print_ast_node(res);

            free(input);
        }
    } else {
        /* printf("\n---- Lexed ----\n"); */
        char **lexed = lex(argv[1]);
        /* print_string_array(lexed); */

        /* printf("\n---- Tokenized ----\n"); */
        Token **tokens = tokenize(lexed);
        /* for (int i = 0; tokens[i] != NULL; i++) */
        /*     print_token(tokens[i]); */

        Parser *p = make_parser(tokens);
        ASTNode *node = parse_expr(p);
        char *s = ast_node_to_str(node);
        printf("%s\n", s);

        ASTNode *res = eval(node);
        s = ast_node_to_str(res);

        printf("res = %s\n", s);
    }
}
