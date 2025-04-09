#include <stdio.h>
#include <Flavio.c>
#include <header.h>

int main() {
    FILE *file;
    char buffer[256];  // Buffer per contenere una riga

    file = fopen("nomefile.txt", "r");
    if (file == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 1;
    }

    // Legge il file riga per riga
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (detCommentsAllLine(buffer) == true) continue;  //skippa solo questa linea
        else if (detCommentsMultiLine == true);  //skippa varie linee
        else if (detCommentsInLine == true){
            //modifica l'attuale linea eliminando il commento interlinea
        }
        
    }

    fclose(file);
    return 0;
}
