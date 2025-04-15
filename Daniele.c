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
    // Salta spazi e * iniziali
    while (isspace((unsigned char)*str) || *str == '*')
        str++;
    // Imposta end alla posizione di = se presente altrimenti alla fine
    const char *assign = strchr(str, '=');
    const char *end;
    if (assign != NULL)
    {
        end = assign;
    }
    else
    {
        end = str + strlen(str);
    }
    // Imposta end al primo carattere non spazio
    while (end > str && isspace((unsigned char)*(end - 1)))
        end--;

    // Copia la stringa iniziale in result fino ad end
    size_t len = end - str;
    char *result = malloc(len + 1);
    if (!result)
        return NULL;

    strncpy(result, str, len);
    result[len] = '\0';

    return result;
}

// Estrae gli identificatori di variabili da una riga e li restituisce in un array
char **get_variabili(const char *riga, int *count)
{
    // Vai avanti finchè non trovi il primo spazio (per escludere il tipo della variabile) o finchè non raggiungi la fine
    while (*riga != ' ' && *riga != '\0')
    {
        riga++;
    }
    // Crea una copia della stringa (strtok modifica la stringa che gli viene passata)
    char *str = strdup(riga);
    if (!str)
        return NULL;

    // Crea un array di variabili
    int capacity = 10;
    int size = 0;
    char **variabili = malloc(capacity * sizeof(char *));
    if (!variabili)
    {
        free(str);
        return NULL;
    }

    // Finchè non è finita la riga, imposta token al prossimo segmento fino a ','
    const char *delim = ",";
    char *token = strtok(str, delim);
    // Elimina eventuali keyword dal primo token
    char *end = token + strlen(token);
    while (end > token && *end != ' ')
    {
        end--;
    }
    if (*end == ' ')
        token = end;
    while (token != NULL)
    {
        // Se lo spazio nell'array è finito allocane altro
        if (size >= capacity)
        {
            capacity *= 2;
            variabili = realloc(variabili, capacity * sizeof(char *));
            if (!variabili)
                break;
        }
        // Elimina * e spazi dagli estremi del token
        char *trimmed = trim(token);
        if (trimmed)
            // Aggiungi il token all'array
            variabili[size++] = trimmed;
        // Passa al prossimo token
        token = strtok(NULL, delim);
    }

    free(str);
    *count = size;
    return variabili;
}

void free_tokens(char **tokens, int count)
{
    // Libera lo spazio occupato dall'array
    for (int i = 0; i < count; i++)
        free(tokens[i]);
    free(tokens);
}

int main()
{

    char riga[] = "int a,b,c, ciao, banana, 9iaci      , acp.so , ',:|";
    int count;
    char **result = get_variabili(riga, &count);

    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: %s, valida= %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);

    printf("\nTest 2:\n");
    char riga2[] = "float _var1, _2good, else, if, supercalifragilistichespiralidoso, var$bad";
    result = get_variabili(riga2, &count);
    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: '%s', valida = %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);

    printf("\nTest 3:\n");
    char riga3[] = "unsigned char *x=1, y, z_1=\"ciao\", while, myVar, 123start";
    result = get_variabili(riga3, &count);
    for (int i = 0; i < count; i++)
    {
        printf("Variabile %d: '%s', valida = %d\n", i, result[i], is_valid(result[i]));
    }
    free_tokens(result, count);

    int a, b = 2;
}