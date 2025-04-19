#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

extern int counters[4]; // numero variabili controllate, variabili invalide, righe commento, file include

// Mattia
char *read_include_file(const char *include_row); // ritorna il contenuto del file da includere
int *file_size(const char *filename);             // ritorna dimenensione = [numero di righe, dimensione in byte]

// Daniele
bool is_keyword(char variabile[]);                       // Ritorna true se l'identificatore è una keyword riservata
int is_invalid(char variabile[]);                        // Ritorna 1 se l'identificatore è invalido, 0 altrimenti
char *trim(const char *str);                             // Isola l'identificatore
void replace(char *s, int start, int end);               // Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
int discard_segment(char *s, char starter, char ending); // Elimina gli array e le stringhe dalla riga
char **get_variabili(const char *riga, int *count);      // Estrae gli identificatori di variabili da una riga e li restituisce in un array
void free_tokens(char **tokens, int count);
void manage_variabili(char *text);

// Flavio
bool detCommentsAllLine(char *stringa);
bool addCommentCounter();
bool commentsInLine(char *riga, bool inComment, const char *start, const char *p, int *iOutput, char *output); // Modifica: restituisce il nuovo stato di inComment e aggiorna iOutput tramite puntatore
char *manageComments(char *originale);

#endif