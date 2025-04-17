#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *leggi_file_include(const char *include_riga)
{
	char *inizio = NULL, *fine = NULL, *contenuto = NULL;
	char apertura, chiusura;
	char nome_file[256];
	size_t lunghezza;
	FILE *file = NULL;
	long size = 0;

	// determino i delimitatori di riga in base al tipo di inclusione: "file.h" o <file.h>
	if ((inizio = strchr(include_riga, '\"')) != NULL)
	{
		apertura = '\"';
		chiusura = '\"';
	}
	else if ((inizio = strchr(include_riga, '<')) != NULL)
	{
		apertura = '<';
		chiusura = '>';
	}
	else
	{
		printf("Errore: riga di inclusione non individuata.\n");
		return NULL;
	}
	fine = strchr(inizio + 1, chiusura); // ritorna il puntatore alla prima occorrenza di chiusura
	if (!fine)
	{
		printf("Errore: riga di inclusione non terminata.\n");
		return NULL;
	}

	// calcolo la lunghezza del nome del file da includere
	lunghezza = fine - inizio - 1;
	strncpy(nome_file, inizio + 1, lunghezza);
	nome_file[lunghezza] = '\0';

	file = fopen(nome_file, "r"); // apro file da includere e ne estraggo il contenuto

	if (!file)
	{
		printf("Impossibile aprire il file incluso.\n");
		return NULL;
	}

	// effettuo la lettura del file e e estraggo il contenuto
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);					 // riporto puntatore all'inizio del file
	contenuto = calloc(size + 1, 1); // allocazione dinamica della memoria (+1 per il terminatore di riga)
	if (!contenuto)
	{
		fclose(file);
		return NULL;
	}

	// leggo tutto il contenuto del file
	fread(contenuto, 1, size, file);
	contenuto[size] = '\0';
	fclose(file);
	return contenuto;
}

int *dimensione_file(const char *nome_file)
{
	int *righe_dimensione = NULL; // array che contiene due elementi (righe file e dimensione in byte)
	int c = 0, linee = 0;
	char buffer[1024];
	long dimensione = 0;
	FILE *file = NULL;

	file = fopen(nome_file, "r");
	if (!file)
	{
		printf("Impossibile aprire il file.\n");
		return NULL;
	}

	righe_dimensione = malloc(2 * sizeof(int)); // allocazione dinamica della memoria

	// calcolo la dimensione del file con fseek(),ftell()
	fseek(file, 0, SEEK_END);
	dimensione = ftell(file);
	rewind(file);

	// conteggio righe
	while ((c = fgetc(file)) != EOF) // leggo ogni carattere e se '\n', -> riga finita
	{
		if (c == '\n')
		{
			linee++;
		}
	}

	// se il file non è vuoto e non termina con \n, aggiungi 1 per l'ultima riga
	if (dimensione > 0 && c != '\n')
	{
		linee++;
	}
	righe_dimensione[0] = linee;
	righe_dimensione[1] = dimensione;
	fclose(file);
	return righe_dimensione;
}

int main()
{
	const char *include_riga = NULL;
	include_riga = "#include <header.h>";
	char *testo = leggi_file_include(include_riga);
	if (testo)
	{
		printf("Contenuto del file: %s\n", testo);
		FILE *f = fopen("ciao.txt", "w"); // problema con riga vuota in mezzo o alla fine
		fputs(testo, f);
		free(testo);
		fclose(f);
	}
	else
		printf("Errore: impossibile leggere il file incluso.\n");

	const char *nome_file = "header.h";
	int *righe_dimensione = dimensione_file(nome_file);
	for (int i = 0; i < 2; i++)
	{
		if (i == 0)
			printf("Numero di righe: %d\n", righe_dimensione[i]);
		else
			printf("Dimensione del file in byte: %d\n", righe_dimensione[i]);
	}
	free(righe_dimensione);
	return 0;
}