#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

char* leggi_file(const char* percorso) {
    FILE* file = fopen(percorso, "r");
    if (!file) {
        perror("Errore nell'apertura del file");
        return NULL;
    }

    // Vai alla fine del file per determinarne la dimensione
    fseek(file, 0, SEEK_END);
    long dimensione = ftell(file);
    rewind(file);  // Torna all'inizio del file

    // Alloca memoria per il contenuto (+1 per il terminatore nullo)
    char* contenuto = malloc(dimensione + 1);
    if (!contenuto) {
        perror("Errore di allocazione memoria");
        fclose(file);
        return NULL;
    }

    // Legge il contenuto del file
    size_t letti = fread(contenuto, 1, dimensione, file);
    contenuto[letti] = '\0';  // Aggiungi terminatore

    fclose(file);
    return contenuto;
}


bool detCommentsAllLine(char *stringa)
{
    int i = 0;
    // Salta tutti gli spazi iniziali
    while (stringa[i] == ' ') i++;
    // Controlla se la riga inizia con //
    if (stringa[i] == '/' && stringa[i+1] == '/')
        return true;
    return false;
}

bool addCommentCounter()
{
    counters[2] += 1;
    return true;
}

// Modifica: restituisce il nuovo stato di inComment e aggiorna iOutput tramite puntatore
bool commentsInLine(char *riga, bool inComment, const char *start, const char *p, int *iOutput, char *output)
{
    bool alreadyAdded = false;
    int lenr = p - start;
    strncpy(riga, start, lenr);
    riga[lenr] = '\0'; // aggiungi terminatore

    if (detCommentsAllLine(riga))
    { // se è una riga interamente di commento, la skippa
        alreadyAdded = addCommentCounter();
        return inComment;
    }

    int beforeOutput = *iOutput;
    bool wroteSomething = false;
    for (int i = 0; riga[i] != '\0'; i++)
    {
        if (riga[i] == '/')
        {
            if (riga[i + 1] == '/')
            {
                if (!alreadyAdded)
                    alreadyAdded = addCommentCounter();
                break;
            }
            if (riga[i + 1] == '*')
            {
                if (!alreadyAdded)
                    alreadyAdded = addCommentCounter();
                inComment = true;
            }
        }

        if (!inComment)
        {
            output[(*iOutput)++] = riga[i];
            wroteSomething = true;
        }

        if (riga[i] == '/' && i > 0 && riga[i - 1] == '*')
        {
            if (!alreadyAdded)
                alreadyAdded = addCommentCounter();
            inComment = false;
        }
    }

    // Se non siamo in commento e abbiamo scritto qualcosa, aggiungi newline
    if (!inComment)
    {
        if (wroteSomething || strlen(riga) == 0) // se era riga vuota originaria
            output[(*iOutput)++] = '\n';
    }
    else if (!alreadyAdded)
    {
        alreadyAdded = addCommentCounter();
    }

    return inComment;
}


char *manageComments(char *originale)
{
    size_t len = strlen(originale); // prendo la lunghezza della stringa originale
    char *output = malloc(len + 1); // alloco al massimo spazio dell'originale + 1

    const char *start = originale;
    const char *p;
    char riga[1024]; // buffer per contenere una riga

    bool inComment = false; // indica se stiamo all'interno dei commenti
    int iOutput = 0;        // indice dell'output

    while ((p = strchr(start, '\n')) != NULL)
    {
        inComment = commentsInLine(riga, inComment, start, p, &iOutput, output);
        start = p + 1;
    }

    // Gestione dell'ultima riga (se non termina con '\n')
    if (*start != '\0')
    {
        const char *pend = start + strlen(start);
        inComment = commentsInLine(riga, inComment, start, pend, &iOutput, output);
    }

    output[iOutput] = '\0';
    printf("%d", counters[2]); // TEST DEL COUNTER DA ELIMINARE
    printf("\n");              // TEST DEL COUNTER DA ELIMINARE
    return output;
}

int main() {
    char* testo = leggi_file("pseudocodice.txt");
    char* nuovo = manageComments(testo);
    printf("%s", nuovo);
}