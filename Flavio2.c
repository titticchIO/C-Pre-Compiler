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

char* manageComments(char* originale){
    size_t len = strlen(originale);    //prendo la lunghezza della stringa originale
    char* output = malloc(len+1);   //alloco al massimo spazio dell'originale + 1

    char* riga = strtok(originale, "\n");   // separo la stringa intera per righe
    bool inComment = false;      //indica se stiamo all'interno dei commenti
    int iOutput = 0;    //indice dell'output
    while (riga != NULL){
        if (detCommentsAllLine(riga) == true) {  // se e' una riga di commento la skippa
            riga = strtok(NULL, "\n");   //passa alla riga successiva
            addCommentCounter();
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
        riga = strtok(NULL, "\n");
    }
    output[iOutput] = '\0';
    printf("%d", counters[2]);   //test del counter
    return output;
}
