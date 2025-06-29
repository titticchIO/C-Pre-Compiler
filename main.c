#include "header.h"
#include "functions.c"

int n_errors = 0;
char *f_input = NULL;
char *f_output = NULL;
bool verb = false;

int main(int argc, char *argv[])
{
    // Test 1: Solo input file (output su stdout)
    // char *input[] = {"prog", "-i", "test1.c"};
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

    char *input[] = {"prog", "--in=test1.c", "-v", "--out=fileoutput.txt"};

    int linput = sizeof(input) / sizeof(input[0]);
    read_args(linput, input);
    process_file(f_input, true);
    if (verb)
    {
        verbose.output_file_bytes = strlen(output);
        print_verbose();
    }
    if (f_output == NULL)
        printf("\n📜 The output text is:\n%s", output);
    else
        write_in_output_file();
    free(output);
    free_array(processed_files, processed_files_count);
    if (verb)
    {
        for (int i = 0; i < verbose.files_included; i++)
        {
            free(verbose.file_sizes[i].name);
        }
        free(verbose.file_sizes);
        for (int i = 0; i < verbose.invalid_variables_count; i++)
        {
            free(verbose.invalid_variables[i].filename);
            free(verbose.invalid_variables[i].identifier);
        }
        free(verbose.invalid_variables);
        free_array(verbose.valid_variables, verbose.valid_variables_count);
    }
    return 0;
};
