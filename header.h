#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

extern bool verb;

extern char *output;
extern int iOutput;
extern int lOld;

extern char *fInput;
extern char *fOutput;

struct Errore
{
    char *nomeFile;
    int numeroRiga;
    char *identificatore;
};
int nErrori;

struct File_sizes
{
    char *name;
    int bytes;
    int lines;
};

struct Verbose
{
    int comments_deleted;  // fatto
    int variables_found;   // fatto
    int invalid_variables; // fatto
    struct Errore *errori; // fatto
    int input_file_bytes;  // fatto
    int input_file_lines;  // fatto
    int output_file_bytes;
    int output_file_lines;
    int files_included;
    struct File_sizes *file_sizes;
};
struct Verbose verbose;

// Mattia
char *read_include_filename(const char *to_read_row); // ritorna il nome del file da includere
char *read_file(const char *to_read);                 // ritorna il contenuto del file specificato
int *file_size(const char *filename);                 // ritorna dimenensione = [numero di righe, dimensione in byte]
void write_in_output_file();                          // scrive nel file di output il codice processato
void discard_word(char *line);                        // elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
int discard_types(char *line);                        // elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio

// Daniele
bool is_keyword(char variabile[]);                                 // Ritorna true se l'identificatore è una keyword riservata
int is_invalid(char variabile[]);                                  // Ritorna 1 se l'identificatore è invalido, 0 altrimenti
char *trim(const char *str);                                       // Isola l'identificatore
void replace(char *s, int start, int end);                         // Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
int discard_segment(char *s, char starter, char ending);           // Elimina segmenti delimitati da starter e ending
char **get_variabili(const char *riga, int *count);                // Estrae gli identificatori di variabili da una riga e li restituisce in un array
void free_tokens(char **tokens, int count);                        // Libera la memoria occupata dall'array tokens
void count_variables(char line[], int *nRigaOrig, char *nomeFile); // Conta le variabili e gli errori in una riga

// Flavio
void addErrore(char *nomeFile, int nRigaOrig, char *variable);
bool detCommentsAllLine(char *stringa);                                                                        // Determina se una riga è interamente un commento
bool addCommentCounter();                                                                                      // Incrementa il contatore dei commenti
bool manageLine(char *riga, bool inComment, const char *start, const char *p, int *nRigaOrig, char *nomeFile); // Gestisce i commenti in una riga
char *manageFile(char *originale, char *nomeFile);                                                             // Rimuove i commenti da una stringa

void stampaErrori(struct Errore errori[], int dimensione);

#endif