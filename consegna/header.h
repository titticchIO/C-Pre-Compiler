#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <malloc.h>

// Variabili globali

extern char **processed_files; // Lista dei file processati per gestire l'inclusione reciproca
extern int processed_files_count;

extern bool verb;    // True se il verbose è da stampare su stdout
extern char *output; // Testo in output
extern int l_old;

extern char *f_input;
extern char *f_output;

// Struttura dati per memorizzare gli errori sugli identificatori
struct Error
{
    char *filename;
    int line_num;
    char *identifier;
};

extern int n_errors;

// Struttura dati per memorizzare le dimensioni (bytes e righe) di un file
struct File_sizes
{
    char *name;
    int bytes;
    int lines;
};

// Struct per memorizzare le statistiche di esecuzione
struct Verbose
{
    int comments_deleted;            // Numero di commenti eliminati
    int variables_found;             // Numero di variabili trovate
    char **valid_variables;          // Array di variabili valide
    int valid_variables_count;       // Numero di variabili valide
    int invalid_variables_count;     // Numero di variabili invalide
    struct Error *invalid_variables; // Array di variabili invalide
    int input_file_bytes;            // Dimensione del file di input in bytes
    int input_file_lines;            // Numero di righe nel file di input
    int output_file_bytes;           // Dimensione del file di output in bytes
    int output_file_lines;           // Numero di righe nel file di output
    int files_included;              // Numero di file inclusi
    struct File_sizes *file_sizes;   // Array di file processati
};
extern struct Verbose verbose;

// Gestione file
void read_args(int argc, char *argv[]);            // Legge gli argomenti della riga di comando e imposta le variabili globali
void process_file(char *filename, bool first);     // Processa il file specificato e gestisce le inclusioni
bool is_in_processed_files(const char *filename);  // Controlla se il file specificato è già stato processato
void add_to_processed_files(const char *filename); // Aggiunge il file specificato alla lista dei file processaati
char *read_file(const char *to_read);              // Estrae il testo del file specificato
char *manage_file(char *original, char *filename); // Gestisce il file specificato, rimuovendo i commenti e risolvendo le inclusioni e ritorna il testo processato
void write_in_output_file();                       // Scrive il codice processato nel file di output

// Gestione riga
bool manage_line(char *line, bool in_comment, const char *start, const char *p, int *n_orig_line, char *filename); // Gestisce i commenti e le inclusioni in una riga
bool check_comment_line(char *string);                                                                             // Controlla se l'intera riga è un commento
int discard_segment(char *s, char starter, char ending);                                                           // Elimina il segmento tra i caratteri starter e ending dalla stringa s
void replace(char *s, int start, int end);                                                                         // Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
char *extract_filename(const char *to_read_row);                                                                   // Estrae il nome del file da includere da una riga di inclusione

// Gestione variabili
void count_variables(char line[], int *current_line_num, char *filename); // Conta le variabili in una riga e aggiorna i contatori in verbose
void handle_define(char *line, int *current_line_num, char *filename);    // Gestisce le direttive #define e aggiorna i contatori in verbose
char **get_variables(char *line, int *count);                             // Estrae gli identificatori di variabili da una riga e li restituisce in un array
char *trim(const char *str);                                              // Estrae un identificatore da un token
char *discard_word(const char *line, char **discarded);                   // elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
char *discard_types(const char *line, int *base_types);                   // elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio
bool already_found(char *variable);                                       // Ritorna True se variable è già stata trovata
bool contains(char **array, int count, char *s);                          // Controlla se la stringa s è già presente nell'array
char **get_invalid_variables();                                           // Ritorna gli identificatori non validi trovati
int is_invalid(char variable[]);                                          // Ritorna 1 se l'identificatore è invalido, 0 altrimenti
bool is_keyword(char variable[]);                                         // Ritorna true se l'identificatore è una keyword riservata
void free_array(char **tokens, int count);                                // Libera lo spazio occupato dall'array

// Gestione verbose
void add_file_to_verbose(char *filename, int size, int lines);                   // Aggiunge il file specificato alla lista dei file processati
bool incr_comment_counter();                                                     // Incrementa il contatore dei commenti eliminati
void add_invalid_variable(char *filename, int current_line_num, char *variable); // Aggiunge la variabile invalida alla struct verbose
void print_verbose();                                                            // Stampa le statistiche nel verbose
void free_verbose();                                                             // Libera le risorse del verbose

#endif