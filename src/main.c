#include "header.h"
#include "functions.c"

int counters[] = {0, 0, 0, 0};

/* char *leggi_file(const char *nome_file)
{
    FILE *file = fopen(nome_file, "r");
    if (!file)
    {
        perror("Errore apertura file");
        return NULL;
    }

    // Vai alla fine del file per determinarne la dimensione
    fseek(file, 0, SEEK_END);
    long lunghezza = ftell(file);
    rewind(file); // Torna all'inizio

    // Alloca memoria per la stringa (+1 per il terminatore)
    char *contenuto = (char *)malloc((lunghezza + 1) * sizeof(char));
    if (!contenuto)
    {
        perror("Errore allocazione memoria");
        fclose(file);
        return NULL;
    }

    // Legge tutto il contenuto
    size_t letti = fread(contenuto, sizeof(char), lunghezza, file);
    contenuto[letti] = '\0'; // Terminatore stringa

    fclose(file);
    return contenuto;
} */

int main()
{
    /* 	char* testo = leggi_file("/home/flavio/Documenti/Git/Homework1Repo/pseudocodice.txt");
        char* nuovo = manageComments(testo);
        printf("%s", nuovo); */
    char *include_riga;
    char *testo, *no_commenti;
    include_riga = "../test_cases/test2/test2.c";
    testo = read_file(include_riga);
    if (testo)
    {
        // printf("Contenuto del file: %s\n", testo);
    }
    else
        printf("Errore: impossibile leggere il file incluso.\n");

    no_commenti = manageComments(testo, include_riga);
    if (no_commenti)
    {
        printf("%s", no_commenti);
    }
    else
        printf("Errore: impossibile eliminare i commenti.\n");

    // if (no_commenti)
    // {
    //     manage_variabili(no_commenti);
    // }
    // else
    // {
    //     printf("Errore: il testo passato a manage_variabili è NULL.\n");
    // }
    printf("%d %d", counters[0], counters[1]);
}
