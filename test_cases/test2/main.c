#include "header.h"
#include "functions.c"

int counters[] = {0, 0, 0, 0};
int nErrori = 0;

void stampaErrori(struct Errore errori[], int dimensione) {
    for (int i = 0; i < dimensione; i++) {
        printf("Errore %d:\n", i + 1);
        printf("  File: %s\n", errori[i].nomeFile);
        printf("  Riga: %d\n", errori[i].numeroRiga);
        printf("  Tipo Variabile: %s\n\n", errori[i].identificatore);
    }
}

void init_verbose() {
    verbose.comments_deleted = 0;
    verbose.variables_found = 0;
    verbose.invalid_variables = 0;
    verbose.errori = NULL;
    verbose.input_file_bytes = 0;
    verbose.input_file_lines = 0;
    verbose.output_file_bytes = 0;
    verbose.output_file_lines = 0;
    verbose.files_included = 0;
}

int main()
{
    init_verbose();
    // char *include_riga;
    // char *testo, *no_commenti;
    // include_riga = "../test_cases/test2/test2.c";
    // testo = read_file(include_riga);
    // if (testo)
    // {
    //     // printf("Contenuto del file: %s\n", testo);
    // }
    // else
    //     printf("Errore: impossibile leggere il file incluso.\n");

    // no_commenti = manageFile(testo, include_riga);
    // if (no_commenti)
    // {
    //     printf("%s", no_commenti);
    // }
    // else
    //     printf("Errore: impossibile eliminare i commenti.\n");

    // printf("%d %d", counters[0], counters[1]);
    // stampaErrori(verbose.errori, nErrori);
    // filepath: /home/flavio/Documenti/Git/Homework1Repo/test_cases/test2/functions.c

    process_file("test2.c", true);

    // Stampa tutti i campi della struct verbose
    printf("Verbose:\n");
    printf("  comments_deleted: %d\n", verbose.comments_deleted);
    printf("  variables_found: %d\n", verbose.variables_found);
    printf("  invalid_variables: %d\n", verbose.invalid_variables);
    printf("  input_file_bytes: %d\n", verbose.input_file_bytes);
    printf("  input_file_lines: %d\n", verbose.input_file_lines);
    printf("  output_file_bytes: %d\n", verbose.output_file_bytes);
    printf("  output_file_lines: %d\n", verbose.output_file_lines);
    printf("  files_included: %d\n", verbose.files_included);

    // Stampa errori se presenti
    if (verbose.errori && verbose.invalid_variables > 0) {
        printf("  errori:\n");
        stampaErrori(verbose.errori, verbose.invalid_variables);
    }
    printf("%s", output);
}


