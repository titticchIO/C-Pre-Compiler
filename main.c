#include "header.h"
#include "functions.c"

int nErrori = 0;
char *fInput = NULL;
char *fOutput = NULL;

int main(int argv, char *args[])
{
    init_verbose();
    bool verb = leggi_args(argv, args); // DA SISTEMARE PER MATTIA
    process_file(fInput, true);
    // Stampa tutti i campi della struct verbose
    if (verb)
        printVerbose();
    if (fOutput == NULL)
        printf("%s", output);
    else
        write_in_output_file(); // DA FAREEEE PER MATTIA
}
