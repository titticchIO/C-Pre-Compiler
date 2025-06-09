#include "header.h"
#include "functions.c"

int nErrori = 0;
char *fInput = NULL;
char *fOutput = NULL;
bool verb = false;

// int main(int argv, char *args[])
// {
//     init_verbose();
//     bool verb = leggi_args(argv, args); // DA SISTEMARE PER MATTIA
//     // Imposta verbose.file_sizes[0] con le dimensioni del file di input
//     // int *finput_sizes = file_size(fInput);
//     // addFile(fInput, finput_sizes[1], finput_sizes[0]);
//     process_file(fInput, true);
//     addDimOutput();
//     // Stampa tutti i campi della struct verbose
//     if (verb)
//         printVerbose();
//     if (fOutput == NULL)
//         printf("%s", output);
//     else
//         write_in_output_file();
// }

int main(int argc, char *argv[])
{
    // char *input[] = {"-i", "test1.c", "-v", "--out=test_output.txt"};
    // char *input[] = {"-i", "test_single_line.c", "-v", "--out=test_output.txt"};
    // int linput = 4;
    leggi_args(argc, argv);
    process_file(fInput, true);
    addDimOutput();
    if (verb)
        printVerbose();
    if (fOutput == NULL)
        printf("%s", output);
    else
        write_in_output_file();
};
