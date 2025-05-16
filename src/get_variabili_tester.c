#include <stdio.h>
#include <string.h>
#include "Daniele.c"

// Aggiungi i prototipi delle tue funzioni
bool is_keyword(char variabile[]);
int is_invalid(char variabile[]);
char *trim(const char *str);
int discard_segment(char *s, char starter, char ending);
void replace(char *s, int start, int end);
char **get_variabili(const char *riga, int *count);
void free_tokens(char **tokens, int count);
void count_variables(char line[]);
void test_single_line(const char *line);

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
    "long long int big = 999;",
    "const int x, y;",

    // Inizializzazioni complesse
    "int a = 1, b = 2, c = a + b;",
    "char *s = \"abc\", *t = \"def\";",
    "float valori[3] = {1.0, 2.0, 3.0}, *punt;",

    // Array + stringhe
    "char nome[10] = \"Mario\";",
    "char lista[3][20] = {\"A\", \"B\", \"C\"};",

    // Casi limite
    "int *a[5], b[3], *c;",
    "int a[], b[], c;",

    // stringa letterale
    "char *s = \"a, bc\";",

    "} a,b,c;",

    // Dichiarazione singola
    "int a;",
    // Dichiarazioni multiple
    "int a; char b; float c;",
    // Assegnazione a funzione
    "int intero=get_numero();"};

void test_get_variables(const char *test_cases[], int num_cases)
{
    int ignored_lines = 0;
    int valid_vars = 0;
    int invalid_vars = 0;

    for (int i = 0; i < num_cases; i++)
    {
        printf("\n🧪 Test #%d:\n  Riga: \"%s\"\n", i + 1, test_cases[i]);
        int count = 0;
        char **vars = get_variabili(test_cases[i], &count);
        if (!vars)
        {
            printf("  ⚠️ Nessuna variabile estratta (riga ignorata o non valida)\n");
            ignored_lines++;
            continue;
        }
        for (int j = 0; j < count; j++)
        {
            int invalid = is_invalid(vars[j]);
            printf("  ➤ Variabile %d: '%s' | %s\n", j + 1, vars[j],
                   invalid ? "Invalida❌" : "Valida✅");
            if (invalid)
                invalid_vars++;
            else
                valid_vars++;
        }
        free_tokens(vars, count);
    }

    printf("\n📊 Risultati finali:\n");
    printf("  ➤ Righe ignorate: %d\n", ignored_lines);
    printf("  ➤ Variabili valide trovate: %d\n", valid_vars);
    printf("  ➤ Variabili invalide trovate: %d\n", invalid_vars);
}

void test_count_variables(const char *test_cases[], int num_cases)
{
    printf("Testing count_variables:\n");
    for (int i = 0; i < num_cases; i++)
    {
        printf("Test case %d: \"%s\"\n", i + 1, test_cases[i]);

        // Creare una copia mutabile della stringa di test
        char *mutable_case = strdup(test_cases[i]);
        if (!mutable_case)
        {
            fprintf(stderr, "Errore di allocazione memoria\n");
            continue;
        }

        // Chiamare count_variables con la copia mutabile
        count_variables(mutable_case);

        // Liberare la memoria allocata per la copia
        free(mutable_case);

        printf("\n");
    }
}

void test_single_line(const char *line)
{
    printf("\n🧪 Test su singola riga:\n  Riga: \"%s\"\n", line);

    // Test di count_variables
    char *mutable_line = strdup(line);
    if (!mutable_line)
    {
        fprintf(stderr, "Errore di allocazione memoria\n");
        return;
    }
    printf("\n🔍 Risultato di count_variables:\n");
    count_variables(mutable_line);
    free(mutable_line);

    // Test di get_variabili
    int count = 0;
    char **vars = get_variabili(line, &count);
    if (!vars)
    {
        printf("\n⚠️ Nessuna variabile estratta (riga ignorata o non valida)\n");
        return;
    }

    printf("\n🔍 Risultato di get_variabili:\n");
    for (int i = 0; i < count; i++)
    {
        int invalid = is_invalid(vars[i]);
        printf("  ➤ Variabile %d: '%s' | %s\n", i + 1, vars[i],
               invalid ? "Invalida❌" : "Valida✅");
    }
    free_tokens(vars, count);
}

// Test delle funzioni get_variabili e is_valid
int main()
{
    int num_cases = sizeof(test_cases) / sizeof(test_cases[0]);
    // test_get_variables(test_cases, num_cases);
    // test_count_variables(test_cases, num_cases);

    // Test su una singola riga
    const char *single_line = "long long int n=5;\n";
    test_single_line(single_line);

    return 0;
}
