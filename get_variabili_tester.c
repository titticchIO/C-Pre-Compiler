#include <stdio.h>
#include <string.h>
#include "Daniele.c"

// Aggiungi i prototipi delle tue funzioni
char **get_variabili(const char *riga, int *count);
int is_invalid(char variabile[]);
void free_tokens(char **tokens, int count);

void test_parser()
{
    const char *test_cases[] = {
        // Variabili semplici
        "int a;",
        "float x, y, z;",
        "char ch = 'a';",
        "double pi = 3.14, e = 2.718;",

        // Puntatori
        "int *ptr;",
        "char *p1, *p2, *p3;",
        "float* a, *b;",

        // Array
        "int a[10];",
        "float b[2], c[5], d;",
        "char ch[20], str[100];",

        // Stringhe
        "char *nome = \"Mario\";",
        "char nome2[] = \"Luigi\";",
        "char *nomi[] = {\"Alice\", \"Bob\", \"Charlie\"};",

        // Combinazioni
        "int a[5], *b, c = 3, *d[2];",
        "char c1, *c2 = \"test\", c3[10];",

        // Righe da ignorare
        "void funzione();",
        "for (int i = 0; i < 10; i++) {}",
        "return a;",
        "x = 42;",
        "enum colori { ROSSO, VERDE, BLU };",
        "typedef struct { int x; } punto;",

        // Nomi invalidi
        "int 1abc;",
        "char nome-utente;",
        "float @val;",

        // Tipi composti
        "unsigned int u1, u2;",
        "long long int big;",
        "const int x, y;",

        // Inizializzazioni complesse
        "int a = 1, b = 2, c = a + b;",
        "char *s = \"abc\", *t = \"def\";",
        "float valori[3] = {1.0, 2.0, 3.0}, *punt;",

        // Macro
        "#define MAX 100",
        "int x = MAX;",

        // Array + stringhe
        "char nome[10] = \"Mario\";",
        "char lista[3][20] = {\"A\", \"B\", \"C\"};",

        // Casi limite
        "int *a[5], b[3], *c;",
        "int (*fp)(int, int);",
        "int a[], b[], c;",

        // dichiarazione singola
        "int a;",
        // stringa letterale
        "char *s = \"abc\";"};

    const int num_cases = sizeof(test_cases) / sizeof(test_cases[0]);

    for (int i = 0; i < num_cases; i++)
    {
        printf("\n🧪 Test #%d:\n  Riga: \"%s\"\n", i + 1, test_cases[i]);
        int count = 0;
        char **vars = get_variabili(test_cases[i], &count);
        if (!vars)
        {
            printf("  ⚠️ Nessuna variabile estratta (riga ignorata o non valida)\n");
            continue;
        }
        for (int j = 0; j < count; j++)
        {
            printf("  ➤ Variabile %d: '%s' | Invalida: %s\n", j + 1, vars[j],
                   is_invalid(vars[j]) ? "✅ Sì" : "❌ No");
        }
        free_tokens(vars, count);
    }
}
// Test delle funzioni get_variabili e is_valid
int main()
{
    test_parser();
    return 0;
}
