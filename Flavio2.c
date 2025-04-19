#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include </home/flavio/Documenti/Git/Homework1Repo/header.h>

bool detCommentsAllLine(char* stringa) {
    if (stringa[0] == '/' && stringa[1] == '/') return true;
    return false;
}

void addCommentCounter() {
    counters[2] += 1;
}

char* commentsInLine(char* riga, bool inComment, const char *start, const char *p, int iOutput){
    
}

char* manageComments(char* originale){
    size_t len = strlen(originale);    //prendo la lunghezza della stringa originale
    char* output = malloc(len+1);   //alloco al massimo spazio dell'originale + 1

    const char *start = originale;
    const char *p;
    char riga[1024]; // buffer per contenere una riga

    bool inComment = false;      //indica se stiamo all'interno dei commenti
    int iOutput = 0;    //indice dell'output

    while ((p = strchr(start, '\n')) != NULL){
        int lenr = p - start;
        strncpy(riga, start, lenr);
        riga[lenr] = '\0'; // aggiungi terminatore
        if (detCommentsAllLine(riga) == true) {  // se e' una riga di commento la skippa
            addCommentCounter();
            start = p + 1;
            continue;    //skippa la riga
        }    
        for (int i = 0; riga[i] != '\0'; i++){    
            if (riga[i] == '/'){    
                if (riga[i+1] == '/') break;   //smette di scrivere
                if (riga[i+1] == '*') inComment = true;
            }
            if (inComment == false) output[iOutput++] = riga[i];    //se non sto nei commenti scrivo
            if (riga[i] == '/' && riga[i-1] == '*'){
                inComment = false;
            }
        }
        if (inComment == false) {output[iOutput++] = '\n';}
        else {addCommentCounter();}    //DA SISTEMARE
        start = p + 1;
    }

    // Gestione dell'ultima riga (se non termina con '\n')
    if (*start != '\0') {
        strncpy(riga, start, sizeof(riga) - 1);
        riga[sizeof(riga) - 1] = '\0';
        if (detCommentsAllLine(riga) == true) {
            addCommentCounter();
        } else {
            for (int i = 0; riga[i] != '\0'; i++) {
                if (riga[i] == '/') {
                    if (riga[i+1] == '/') break;
                    if (riga[i+1] == '*') inComment = true;
                }
                if (inComment == false) output[iOutput++] = riga[i];
                if (riga[i] == '/' && riga[i-1] == '*') {
                    inComment = false;
                }
            }
            if (inComment == false) {output[iOutput++] = '\n';}
            else {addCommentCounter();}
        }
    }

    output[iOutput] = '\0';
    printf("%d", counters[2]);   //test del counter
    return output;
}
