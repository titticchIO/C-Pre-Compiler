#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <malloc.h>

// Global variables

extern char **processed_files;
extern int processed_files_count;

extern bool verb;
extern char *output;
extern int l_old;

extern char *f_input;
extern char *f_output;

// Data structures
struct Error
{
    char *filename;   // Name of the file
    int line_num;     // Line number
    char *identifier; // Identifier
};
extern int n_errors; // Number of errors

struct File_sizes
{
    char *name; // File name
    int bytes;  // File size in bytes
    int lines;  // Number of lines in the file
};

struct Verbose
{
    int comments_deleted;            // Number of comments deleted
    int variables_found;             // Number of variables found
    char **valid_variables;          // Array of valid variables
    int valid_variables_count;       // Number of valid variables
    int invalid_variables_count;     // Number of invalid variables
    struct Error *invalid_variables; // Array of invalid variables
    int input_file_bytes;            // Input file size in bytes
    int input_file_lines;            // Number of lines in the input file
    int output_file_bytes;           // Output file size in bytes
    int output_file_lines;           // Number of lines in the output file
    int files_included;              // Number of included files
    struct File_sizes *file_sizes;   // Array of file sizes
};
struct Verbose verbose;

// Mattia

char *extract_filename(const char *to_read_row);        // Estrae il nome del file da includere da una riga di inclusione
char *read_file(const char *to_read);                   // Estrae il testo del file specificato
void write_in_output_file();                            // Scrive il codice processato nel file di output
char *discard_word(const char *line);                   // elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
char *discard_types(const char *line, int *base_types); // elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio

// Daniele

bool already_found(char *variable);                                // Ritorna True se variable è già stata trovata
bool is_keyword(char variabile[]);                                 // Ritorna true se l'identificatore è una keyword riservata
int is_invalid(char variabile[]);                                  // Ritorna 1 se l'identificatore è invalido, 0 altrimenti
char *trim(const char *str);                                       // Estrae un identificatore da un token
void replace(char *s, int start, int end);                         // Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
int discard_segment(char *s, char starter, char ending);           // Elimina il segmento tra i caratteri starter e ending dalla stringa s
bool contains(char **array, int count, char *s);                   // Controlla se la stringa s è già presente nell'array
char **get_invalid_variables();                                    // Ritorna gli identificatori non validi trovati
bool contains(char **array, int count, char *s);                   // Controlla se la stringa s è già presente nell'array
char **get_variables(char *riga, int *count);                      // Estrae gli identificatori di variabili da una riga e li restituisce in un array
void free_array(char **tokens, int count);                         // Libera lo spazio occupato dall'array
void count_variables(char line[], int *nRigaOrig, char *nomeFile); // Conta le variabili in una riga e aggiorna i contatori in verbose
void process_file(char *filename, bool first);                     // Processa il file specificato e gestisce le inclusioni
void add_file(char *fileName, int size, int lines);                // Aggiunge il file specificato alla lista dei file processati

// Flavio
void add_invalid_variable(char *nomeFile, int nRigaOrig, char *variable);                                       // Aggiunge la variabile invalida alla struct verbose
bool check_comment_line(char *stringa);                                                                         // Controlla se l'intera riga è un commento
bool add_comment_counter();                                                                                     // Incrementa il contatore dei commenti eliminati
bool manage_line(char *riga, bool inComment, const char *start, const char *p, int *nRigaOrig, char *nomeFile); // Gestisce i commenti e le inclusioni in una riga
char *manage_file(char *originale, char *nomeFile);                                                             // Gestisce il file specificato, rimuovendo i commenti e risolvendo le inclusioni e ritorna il testo processato
void print_verbose();                                                                                           // Stampa le statistiche nel verbose
void read_args(int argv, char *args[]);                                                                         // Legge gli argomenti della riga di comando e imposta le variabili globali
bool is_in_processed_files(const char *filename);                                                               // Controlla se il file specificato è già stato processato
void add_to_processed_files(const char *filename);                                                              // Aggiunge il file specificato alla lista dei file processaati

#endif