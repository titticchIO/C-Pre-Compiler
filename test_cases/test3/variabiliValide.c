
#include "variabiliNonValide.c"     

char Qui Inizia variabiliValide;    //non puo contenere spazi
//Saltiamo le banali dichiarazioni semplici, multiple o con inizializzazione gia verificate con test1 e test2
int *ptr;                           //dichiarazione di puntatore
float x[2], *y[5];                  //dichiarazione di array
char *nomi[] = {"Alice", "Bob"};    //dichiarazione di array di puntatori
char *nome1 = "Mario";              //dichiarazione di puntatore a stringa
char  nome2[] = "Luigi";            //dichiarazione di array di caratteri

void funzione();                    //dichiarazione di funzione, NON di variabile   => ignorata
for (int i = 0; i < 10; i++) {}     //ciclo for, NON dichiarazione di variabile     => ignorata
return a;                           //return, NON dichiarazione di variabile        => ignorata
x = 42;                             //assegnazione, NON dichiarazione di variabile  => ignorata

unsigned int u1, u2;                //dichiarazione con modificatore di tipo
unsigned long long int big = 999;   //dichiarazione con modificatore di tipo multipli ed assegnazione
const float f1, f2;                 //dichiarazione multipla con modificatori di tipo

int intero = get_numero();          //chiamata a funzione
nome = getNome();                   //non è una dichiarazione ma un'assegnazione
#define COSTANTE 1000               //definizione di macro