#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* leggi_file_include(const char* include_riga) {
  const char *inizio = NULL, *fine = NULL;
  char apertura, chiusura;
  size_t lunghezza;
  char nome_file[256];
  FILE *file = NULL;
  long size = 0;
  char* contenuto = NULL;

  // determino i delimitatori di riga in base al tipo di inclusione (se " " oppure <>)
  if ((inizio = strchr(include_riga, '\"')) != NULL) {
    apertura = '\"';
    chiusura = '\"';
  } else if ((inizio = strchr(include_riga, '<')) != NULL) {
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
  lunghezza = fine - inizio - 1;
  strncpy(nome_file, inizio + 1, lunghezza);
  nome_file[lunghezza] = '\0';

  // apro file da includere 
  file = fopen(nome_file, "r");
  if (!file) {
    printf("Impossibile aprire il file incluso.\n");
    return NULL;
  }

  // trova dimensione del file da includere
  fseek(file, 0, SEEK_END);
  size = ftell(file);
  rewind(file); // riporto puntatore all'inizio del file

  // allocazione dinamica della memoria per il contenuto del file (+1 per il terminatore di riga)
  contenuto = malloc(size + 1);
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

int* dimensione_file(const char* nome_file) {
  int *righe_dimensione = NULL;
  int size = 0, c = 0, linee = 0;
  long dimensione = 0;
  FILE *file = NULL;

  file = fopen(nome_file, "r");
  if (!file) {
    printf("Impossibile aprire il file.\n");
    return NULL;
  }
  // leggo uno alla volta i caratteri del file, fino a EOF (che è -1)
  while ((c = fgetc(file)) != EOF) {
    if (c == '\n') linee++;
  }
  righe_dimensione = malloc((size+1) * sizeof(int)); // allocazione dinamica della memoria
  righe_dimensione[size] = linee; // aggiungo numero di righe
  size++; //dimensione incrementa

  // vado alla fine del file e ne calcolo la dimensione con ftell
  fseek(file, 0, SEEK_END);
  dimensione = ftell(file);
  righe_dimensione[size] = dimensione;
  rewind(file);
  return righe_dimensione;
}

int main() {
  const char* include_riga = NULL;
  include_riga = "#include \"header.h\"";
  char* testo = leggi_file_include(include_riga);
  if (testo) {
    printf(testo);
    free(testo);
  } else printf("Errore: impossibile leggere il file incluso.\n");

  const char* nome_file = "header.h";
  int* righe_dimensione = dimensione_file(nome_file);
  for (int i=0; i<2; i++) {
    if (i == 0) printf("Numero di righe:%d\n", righe_dimensione[i]);
    else printf("Dimensione del file in byte:%d\n", righe_dimensione[i]);
  }
  free(righe_dimensione);
  return 0;
}