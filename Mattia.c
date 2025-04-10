#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* leggiFileDaInclude(const char* includeRiga) {
  // individuo inizio del nome del file da includere con " o <
  const char* inizio = strchr(includeRiga, '\"'); // trova il primo carattere " nella riga
  if (!inizio) inizio = strchr(includeRiga, '<'); // trova il primo carattere < nella riga

  // individuo il termine del nome del file da includere con " o <
  const char* fine = strrchr(includeRiga, '\"'); // trovo ultimo carattere " nella riga
  if (!fine) fine = strrchr(includeRiga, '<'); // trovo ultimo carattere < nella riga
}