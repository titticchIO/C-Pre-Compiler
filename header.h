#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Global variables

extern bool verb;
extern char *output;
extern int iOutput;
extern int lOld;

extern char *fInput;
extern char *fOutput;

// Data structures
struct Errore
{
    char *nomeFile;       // Name of the file
    int numeroRiga;       // Line number
    char *identificatore; // Identifier
};
extern int nErrori; // Number of errors

struct File_sizes
{
    char *name; // File name
    int bytes;  // File size in bytes
    int lines;  // Number of lines in the file
};

struct Verbose
{
    int comments_deleted;             // Number of comments deleted
    int variables_found;              // Number of variables found
    char **valid_variables;           // Array of valid variables
    int valid_variables_count;        // Number of valid variables
    int invalid_variables_count;      // Number of invalid variables
    struct Errore *invalid_variables; // Array of invalid variables
    int input_file_bytes;             // Input file size in bytes
    int input_file_lines;             // Number of lines in the input file
    int output_file_bytes;            // Output file size in bytes
    int output_file_lines;            // Number of lines in the output file
    int files_included;               // Number of included files
    struct File_sizes *file_sizes;    // Array of file sizes
};
struct Verbose verbose;

// Mattia

char *read_include_filename(const char *to_read_row);   // Returns the name of the file to include
char *read_file(const char *to_read);                   // Returns the content of the specified file
int *file_size(const char *filename);                   // Returns dimensions = [number of lines, size in bytes]
void write_in_output_file();                            // Writes the processed code to the output file
char *discard_word(const char *line);                   // elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
char *discard_types(const char *line, int *base_types); // elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio

// Daniele
bool is_keyword(char variabile[]);                       // Returns true if the identifier is a reserved keyword
int is_invalid(char variabile[]);                        // Returns 1 if the identifier is invalid, 0 otherwise
char *trim(const char *str);                             // Isolates the identifier
void replace(char *s, int start, int end);               // Replaces the interval [start, end] of string s with spaces
int discard_segment(char *s, char starter, char ending); // Removes segments delimited by starter and ending
char **get_invalid_variables();
bool contains(char **array, int count, char *s);                   // Controlla se la stringa s è già presente nell'array
char **get_variabili(char *riga, int *count);                      // Extracts variable identifiers from a line and returns them in an array
void free_tokens(char **tokens, int count);                        // Frees the memory occupied by the tokens array
void count_variables(char line[], int *nRigaOrig, char *nomeFile); // Counts variables and errors in a line

// Flavio
void addErrore(char *nomeFile, int nRigaOrig, char *variable);                                                 // Adds an error to the list
bool detCommentsAllLine(char *stringa);                                                                        // Determines if a line is entirely a comment
bool addCommentCounter();                                                                                      // Increments the comment counter
bool manageLine(char *riga, bool inComment, const char *start, const char *p, int *nRigaOrig, char *nomeFile); // Manages comments in a line
char *manageFile(char *originale, char *nomeFile);                                                             // Removes comments from a string

void stampaErrori(struct Errore invalid_variables[], int dimensione); // Prints the list of errors

// Additional functions
void process_file(char *filename, bool first);     // Processes a file
void addFile(char *fileName, int size, int lines); // Adds a file to the verbose structure
void printVerbose();                               // Prints verbose information
void init_verbose();                               // Initializes the verbose structure
bool leggi_args(int argv, char *args[]);           // Reads command-line arguments
void addDimOutput();                               // Updates the output file size in the verbose structure

#endif