#include "header.h"
#include "functions.c"

int counters[] = {0, 0, 0, 0};
int nErrori = 0;

void stampaErrori(struct Errore errori[], int dimensione) {
    for (int i = 0; i < dimensione; i++) {
        printf("Errore %d:\n", i + 1);
        printf("  File: %s\n", errori[i].nomeFile);
        printf("  Riga: %d\n", errori[i].numeroRiga);
        printf("  Tipo Variabile: %s\n\n", errori[i].tipoVariabile);
    }
}

int main()
{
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
    stampaErrori(lErrori, nErrori);

}


