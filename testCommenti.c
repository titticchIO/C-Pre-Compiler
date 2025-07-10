
//Abbiamo gia incluso questi file in test3.c, => NON verranno inclusi di nuovo!
#include <string.h>     //rimarrà una riga vuota
#include <stdlib.h>     //rimarrà una riga vuota
#include <stdio.h>      //rimarrà una riga vuota

//commento1: \0 \n ; fffffffff 
/*commento2: //Abbiamo un commento in un commento... verrà rimosso? */
//int x = 12;

char *Qui Inizia testCommenti = "Commenti // o /* all'interno di una stringa vengono ignorati!! */";

