#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* leggiFileDaInclude(const char* includeRiga) {
  const char *inizio = NULL, *fine = NULL;
  char apertura, chiusura;

  // determino i delimitatori di riga in base al tipo di inclusione (se " " oppure <>)
  if ((inizio = strchr(includeRiga, '\"')) != NULL) {
    apertura = '\"';
    chiusura = '\"';
  } else if ((inizio = strchr(includeRiga, '<')) != NULL) {
    apertura = '<';
    chiusura = '>';
  } else {
    printf("Errore: riga di inclusione non individuata.\n");
    return NULL;
  }

  // determino posizione della chisura
  fine = strchr(inizio + 1, chiusura);
  if (!fine) {
    printf("Errore: riga di inclusione non terminata.\n");
    return NULL;
  }
  
  // estraggo il nome del file da includere grazie ai valori dei puntatori inizio e fine
  char nomeFile[256];
  size_t lunghezza = fine - inizio - 1;
  strncpy(nomeFile, inizio + 1, lunghezza);
  nomeFile[lunghezza] = '\0';

  // apro file da includere 
  FILE *file = fopen(nomeFile, "r");
  if (!file) {
    printf("Impossibile aprire il file incluso.\n");
    return NULL;
  }

  // trova dimensione del file da includere
  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  rewind(file); // riporto puntatore all'inizio del file

  // allocazione dinamica della memoria per il contenuto del file (+1 per il terminatore di riga)
  char* contenuto = malloc(size + 1);
  if (!contenuto) {
    fclose(file);
    return NULL;
  }

  // leggo tutto il contenuto del file
  fread(contenuto, 1, size, file);
  contenuto[size] = '\0';
  fclose(file);
  return contenuto;
}

int main() {
  const char* includeRiga = "#include \"header.h\"";
  char* testo = leggiFileDaInclude(includeRiga);
  if (testo) {
    printf(testo);
    free(testo);
  } else printf("Errore: impossibile leggere il file incluso.\n");
  return 0;
}