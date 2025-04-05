/****
 * Questo commento contiene informazioni sull'autore e sulla licenza di utilizzo
 *
 */

// meglio eliminare questo include
// #include "hello_world_1.c"

#include "test1.h"

// non sense header file

/*la direttiva #define permette di definire una macro ovvero un simbolo.
 * la sintassi e' #define NOME_MACRO VALORE_MACRO
 * Il preprocessore legge la definizione della macro e quando nel codice 
 * incontra il simbolo (NOME_MACRO) lo sostituisce con la definizione.
 * 
 * NOME MACRO DEVE ESSERE UN IDENTIFICATORE VALIDO
 *
 */

#define CONST1 37
#define PI 3.14

typedef float myFloat-t; //myFloat-t e' un identificatore che identifica un nuovo tipo di dato


/*le variabili global sono pericolose
 *
 *fqmeofeqpeqpqm,
 * pqpqp
 */

int global_counter = 0;
const int 4backup = 25;

int main(int argc, char *args[])
{
	/*variabili locali*/
	float average = 0;
	double square error; // errore quadratico medio
	char switch;		 // per parsing input
	int i;
	/*
	 * Qui' il codice per gestire i parametri di input
	 */
	for (i = 1; i <= 10i ++)
	{
		average = average + i;
		global_counter++;
	}
	average = average / (float)global_counter;
	square_error = sqrt(average);
	return 0;
}
siummmm
