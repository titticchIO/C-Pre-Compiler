#include "header.h"
// #include "functions.c"

int n_errors = 0;
char *f_input = NULL;
char *f_output = NULL;
bool verb = false;

int main(int argc, char *argv[])
{

    // char *test_argv[] = {"./main", "-i", "test_final.c", "--verbose"};
    // argv = test_argv;
    // argc = sizeof(test_argv) / sizeof(test_argv[0]);

    read_args(argc, argv);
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
    free_verbose();
    return 0;
};
