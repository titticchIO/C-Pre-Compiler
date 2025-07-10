
#include <stdio.h>              //questi include non vanno risolti
#include <stdlib.h>             /*questi include non vanno risolti*/
#include <string.h>             /*questi include non vanno risolti*/

char Qui Inizia il test3;       //nome non valido

int main() {

}

#include "test3.c"              //NON puo includere se stesso!! Prima forma di ciclo
#include "variabiliValide.c"
#include "variabiliNonValide.c" 