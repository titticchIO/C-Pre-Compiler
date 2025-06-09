#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

char *read_include_filename(const char *to_read_row)
{
	char buffer[512];
	char *token, *start, *end;
	char *filename;
	size_t length;

	// Copia della riga perché strtok la modifica
	strncpy(buffer, to_read_row, sizeof(buffer));
	buffer[sizeof(buffer) - 1] = '\0';

	// Verifica che la prima parola sia "#include"
	token = strtok(buffer, " \t\n");
	if (!token || strcmp(token, "#include") != 0)
	{
		return NULL;
	}

	// Ottiene il secondo token: deve essere del tipo "file.h"
	token = strtok(NULL, " \t\n");
	if (!token || token[0] != '\"')
	{
		return NULL;
	}

	start = strchr(token, '\"');
	end = strchr(start + 1, '\"');

	// Estrae il nome del file e lo ritorna
	length = end - start - 1;
	filename = malloc(length + 1);
	strncpy(filename, start + 1, length);
	filename[length] = '\0';
	return filename;
}

char *read_file(const char *to_read)
{
	char *content;
	FILE *file;
	long size;

	file = fopen(to_read, "r");
	if (!file)
	{
		printf("Impossibile aprire il file.\n");
		return NULL;
	}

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
	int c, rows;
	long size;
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
	return 0;
}

void write_in_output_file()
{
	FILE *file;
	file = fopen(fOutput, "w");
	if (file == NULL)
	{
		perror("Errore nell'apertura del file");
		return;
	}
	fprintf(file, "%s", output);
	fclose(file);
}

void discard_word(char *line) // elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
{
	char *token = strtok(line, " \t");
	if (token != NULL)
	{
		char *rest = strtok(NULL, "");
		if (rest != NULL)
		{
			// copia il resto della stringa all'inizio
			while (*rest == ' ' || *rest == '\t')
				rest++; // salta eventuali spazi dopo la parola
			strcpy(line, rest);
		}
		else
		{
			// se non c'è altro dopo la prima parola, la stringa diventa vuota
			line[0] = '\0';
		}
	}
}

// elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio
char *discard_types(const char *line, int *base_types)
{
	char *types[] = {"auto", "enum", "register", "typedef", "extern", "union", "char", "float", "short",
					 "unsigned", "const", "signed", "void", "static", "int", "long", "struct", "_Packed", "double", "bool",
					 "_Bool", "FILE", "time_t", "clock_t", "int8_t", "int16_t", "int32_t", "int64_t", "uintmax_t", "intmax_t"};
	size_t num_types = sizeof(types) / sizeof(types[0]);
	int count = 0;
	int is_type;
	char word[64];
	char *result = NULL;

	char *line_copy = strdup(line);
	if (!line_copy)
		return NULL;

	char *p = line_copy;
	// Salta spazi iniziali
	while (*p && isspace((unsigned char)*p))
		p++;
	char *first_non_type = p;

	// Rimuovi solo i tipi base all'inizio
	while (*p)
	{
		// Trova la fine della prossima parola
		char *word_start = p;
		while (*p && !isspace((unsigned char)*p))
			p++;

		// Estrai la parola
		size_t word_len = p - word_start;
		if (word_len == 0)
			break;
		strncpy(word, word_start, word_len);
		word[word_len] = '\0';

		// Conteggio dei tipi
		is_type = 0;
		for (size_t i = 0; i < num_types; i++)
			if (strcmp(word, types[i]) == 0)
				is_type = 1;
		if (is_type)
		{
			count++;
		}
		else
		{
			// Non è un tipo base: fermati qui
			first_non_type = word_start;
			break;
		}
		// Salta eventuali spazi dopo la parola
		while (*p && isspace((unsigned char)*p))
			p++;
		first_non_type = p;
	}
	result = strdup(first_non_type);
	free(line_copy);
	*base_types = count;
	return result;
}