#include <stdio.h>
#include <stdlib.h>
#include </home/flavio/Documenti/Git/Homework1Repo/Flavio2.c>

char* leggi_file(const char* nome_file) {
    FILE* file = fopen(nome_file, "r");
    if (!file) {
        perror("Errore apertura file");
        return NULL;
    }

    // Vai alla fine del file per determinarne la dimensione
    fseek(file, 0, SEEK_END);
    long lunghezza = ftell(file);
    rewind(file); // Torna all'inizio

    // Alloca memoria per la stringa (+1 per il terminatore)
    char* contenuto = (char*)malloc((lunghezza + 1) * sizeof(char));
    if (!contenuto) {
        perror("Errore allocazione memoria");
        fclose(file);
        return NULL;
    }

    // Legge tutto il contenuto
    size_t letti = fread(contenuto, sizeof(char), lunghezza, file);
    contenuto[letti] = '\0'; // Terminatore stringa

    fclose(file);
    return contenuto;
}

int main(){
	char* testo = leggi_file("/home/flavio/Documenti/Git/Homework1Repo/pseudocodice.txt");
	char* nuovo = manageComments(testo);
    printf("%s", nuovo);
}
