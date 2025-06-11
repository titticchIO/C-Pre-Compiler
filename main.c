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
    // Test 1: Solo input file (output su stdout)
    char *input[] = {"prog", "-i", "test1.c"};
    // Test 2: Input file con --in=
    // char *input[] = {"prog", "--in=test2.c"};
    // Test 3: Input file e output file (output su file)
    // char *input[] = {"prog", "-i", "test1.c", "-o", "out3.txt"};
    // Test 4: Input file, output file e verbose (output su file, statistiche su stdout)
    // char *input[] = {"prog", "-i", "test1.c", "-o", "out4.txt", "-v"};
    // Test 5: Input file e --out=
    // char *input[] = {"prog", "--in=test1.c", "--out=out5.txt"};
    // Test 6: Input file e --verbose (output su stdout, statistiche su stdout)
    // char *input[] = {"prog", "-i", "test1.c", "--verbose"};
    // Test 7: Solo verbose e input (ordine opzioni diverso)
    // char *input[] = {"prog", "-v", "--in=test1.c"};
    // Test 8: Solo nome file input (output su stdout)
    // char *input[] = {"prog", "test1.c"};
    // Test 9: Verbose e solo nome file input (output e statistiche su stdout)
    // char *input[] = {"prog", "-v", "test1.c"};
    // Test 10: Output file senza verbose
    // char *input[] = {"prog", "test1.c", "-o", "out10.txt"};
    // Test 11: Output file con verbose
    // char *input[] = {"prog", "test1.c", "-o", "out11.txt", "-v"};

    int linput = sizeof(input) / sizeof(input[0]);
    read_args(linput, input);
    process_file(fInput, true);
    addDimOutput();
    if (verb)
        printVerbose();
    if (fOutput == NULL)
        printf("%s", output);
    else
        write_in_output_file();
};
