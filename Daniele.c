#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
/*
1. Il primo carattere in un identificatore deve essere una lettera o
   underscore ( _ ) e può essere seguito solo da caratteri alfanumerici o
   underscore
2. Le parole chiave non possono essere utilizzate come identificatore
3. Gli identificatori non devono avere una lunghezza superiore a 31 caratteri
*/

// clang-format off
char *keywords[] = {"auto", "else", "long", "switch", "break", "enum", "register", "typedef", "case", "extern", "return",
    "union", "char", "float", "short", "unsigned", "const", "for", "signed", "void", "continue", "goto", "sizeof", "volatile",
    "default", "if", "static", "while", "do", "int", "struct", "_Packed", "double"};
// clang-format on

int keywords_len = sizeof(keywords) / sizeof(keywords[0]);

bool is_keyword(char variabile[])
{
    for (int i = 0; i < keywords_len; i++)
        if (strcmp(keywords[i], variabile) == 0)
            return true;
    return false;
}

int is_valid(char variabile[])
{
    if (isdigit(variabile[0]) || is_keyword(variabile) || strlen(variabile) > 31)
    {
        return 0;
    }

    for (int i = 0; i < strlen(variabile); i++)
        if (!(isalnum(variabile[i]) || variabile[i] == '_'))
            return 0;

    return 1;
}

// Rimuove spazi all'inizio e alla fine
char *trim(const char *str)
{
    while (isspace((unsigned char)*str))
        str++;

    const char *end = str + strlen(str);
    while (end > str && isspace((unsigned char)*(end - 1)))
        end--;

    size_t len = end - str;
    char *result = malloc(len + 1);
    if (!result)
        return NULL;

    strncpy(result, str, len);
    result[len] = '\0';

    return result;
}

char **get_variabili(const char *input, const char *delim, int *count)
{
    while (*input != ' ' && *input != '\0')
    {
        input++;
    }

    char *str = strdup(input);
    if (!str)
        return NULL;

    int capacity = 10;
    int size = 0;
    char **tokens = malloc(capacity * sizeof(char *));
    if (!tokens)
    {
        free(str);
        return NULL;
    }

    char *token = strtok(str, delim);
    while (token != NULL)
    {
        if (size >= capacity)
        {
            capacity *= 2;
            tokens = realloc(tokens, capacity * sizeof(char *));
            if (!tokens)
                break;
        }

        char *trimmed = trim(token);
        if (trimmed)
            tokens[size++] = trimmed;

        token = strtok(NULL, delim);
    }

    free(str);
    *count = size;
    return tokens;
}

void free_tokens(char **tokens, int count)
{
    for (int i = 0; i < count; i++)
        free(tokens[i]);
    free(tokens);
}

int main()
{

    char riga[] = "int a,b,c, ciao, banana, 9iaci      , acp.so , ',:|";
    int count;
    char **result = get_variabili(riga, ",", &count);

    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: %s, valida= %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);

    printf("\nTest 2:\n");
    char riga2[] = "float _var1, _2good, else, if, supercalifragilistichespiralidoso, var$bad";
    result = get_variabili(riga2, ",", &count);
    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: '%s', valida = %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);

    printf("\nTest 3:\n");
    char riga3[] = "char x, y, z_1, while, myVar, 123start";
    result = get_variabili(riga3, ",", &count);
    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: '%s', valida = %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);
}