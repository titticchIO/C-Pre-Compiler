#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_file(const char *to_read) // ritorna il contenuto del file da includere
{
	char *start, *end, *content;
	char opening, closure;
	char filename[256];
	size_t length;
	FILE *file;
	long size = 0;

	// determino i delimitatori di riga in base al tipo di inclusione: "file.h" o <file.h>
	if ((start = strchr(to_read, '\"')) != NULL)
	{
		opening = '\"';
		closure = '\"';
	}
	else if ((start = strchr(to_read, '<')) != NULL)
	{
		opening = '<';
		closure = '>';
	}
	else
	{
		// riga di inclusione non individuata
		file = fopen(to_read, "r");
		if (!file)
		{
			printf("Impossibile aprire il file incluso.\n");
			return NULL;
		}

		// calcolo dimensione del contenuto
		fseek(file, 0, SEEK_END);
		size = ftell(file);
		rewind(file);

		content = calloc(size + 1, 1); // allocazione dinamica della memoria (+1 per il terminatore di riga)
		if (!content)
		{
			fclose(file);
			return NULL;
		}

		// leggo tutto il contenuto del file
		fread(content, 1, size, file);
		content[size] = '\0';
		fclose(file);
		return content;
	}

	end = strchr(start + 1, closure); // ritorna il puntatore alla prima occorrenza di closure
	if (!end)
	{
		printf("Errore: riga di inclusione non terminata.\n");
		return NULL;
	}

	// calcolo la lunghezza del nome del file da includere
	length = end - start - 1;
	strncpy(filename, start + 1, length);
	filename[length] = '\0';

	// apro file da includere e ne estraggo il contenuto
	file = fopen(filename, "r");
	if (!file)
	{
		printf("Impossibile aprire il file incluso.\n");
		return NULL;
	}

	// calcolo dimensione del contenuto
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);

	content = calloc(size + 1, 1); // allocazione dinamica della memoria (+1 per il terminatore di riga)
	if (!content)
	{
		fclose(file);
		return NULL;
	}

	// leggo tutto il contenuto del file
	fread(content, 1, size, file);
	content[size] = '\0';
	fclose(file);
	return content;
}

int *file_size(const char *filename) // ritorna dimenensione = [numero di righe, dimensione in byte]
{
	int *rows_size; // array che contiene due elementi (righe file e dimensione in byte)
	int c = 0, rows = 0;
	long size = 0;
	FILE *file;

	file = fopen(filename, "r");
	if (!file)
	{
		printf("Impossibile aprire il file.\n");
		return NULL;
	}

	rows_size = malloc(2 * sizeof(int)); // allocazione dinamica della memoria

	// calcolo la dimensione del file con fseek(),ftell()
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);

	// conteggio righe
	while ((c = fgetc(file)) != EOF) // leggo ogni carattere e se '\n', -> riga finita
	{
		if (c == '\n')
		{
			rows++;
		}
	}

	// se il file non è vuoto e non termina con \n, aggiungi 1 per l'ultima riga
	if (size > 0 && c != '\n')
	{
		rows++;
	}
	rows_size[0] = rows;
	rows_size[1] = size;
	fclose(file);
	return rows_size;
}

int main()
{
	char *include_riga = "Daniele.c";
	char *testo = read_file(include_riga);
	printf("%s", testo);
	// int dimensione = file_size(include_riga);
	return 0;
}