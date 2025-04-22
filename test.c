#include <stdbool.h>


bool commentsInLine(char *riga, bool inComment, const char *start, const char *p, int *iOutput, char *output)
{
	bool alreadyAdded = false;
	int lenr = p - start;
	strncpy(riga, start, lenr);
	riga[lenr] = '\0'; // aggiungi terminatore

	if (detCommentsAllLine(riga))
	{ // se è una riga interamente di commento, la skippa
		alreadyAdded = addCommentCounter();
		return inComment;
	}

	int beforeOutput = *iOutput;
	bool wroteSomething = false;
	for (int i = 0; riga[i] != '\0'; i++)
	{
		if (riga[i] == '/')
		{
			if (riga[i + 1] == '/')
			{
				if (!alreadyAdded)
					alreadyAdded = addCommentCounter();
				break;
			}
			if (riga[i + 1] == '*')
			{
				if (!alreadyAdded)
					alreadyAdded = addCommentCounter();
				inComment = true;
			}
		}

		if (!inComment)
		{
			output[(*iOutput)++] = riga[i];
			wroteSomething = true;
		}

		if (riga[i] == '/' && i > 0 && riga[i - 1] == '*')
		{
			if (!alreadyAdded)
				alreadyAdded = addCommentCounter();
			inComment = false;
		}
	}

	// Se non siamo in commento e abbiamo scritto qualcosa, aggiungi newline
	if (!inComment)
	{
		if (wroteSomething || strlen(riga) == 0) // se era riga vuota originaria
			output[(*iOutput)++] = '\n';
	}
	else if (!alreadyAdded)
	{
		alreadyAdded = addCommentCounter();
	}

	return inComment;
}

char *manageComments(char *originale)
{
	size_t len = strlen(originale); // prendo la lunghezza della stringa originale
	char *output = malloc(len + 1); // alloco al massimo spazio dell'originale + 1

	const char *start = originale;
	const char *p;
	char riga[1024]; // buffer per contenere una riga

	bool inComment = false; // indica se stiamo all'interno dei commenti
	int iOutput = 0;		// indice dell'output

	while ((p = strchr(start, '\n')) != NULL)
	{
		inComment = commentsInLine(riga, inComment, start, p, &iOutput, output);
		start = p + 1;
	}

	// Gestione dell'ultima riga (se non termina con '\n')
	if (*start != '\0')
	{
		const char *pend = start + strlen(start);
		inComment = commentsInLine(riga, inComment, start, pend, &iOutput, output);
	}

	output[iOutput] = '\0';
	printf("%d", counters[2]); // TEST DEL COUNTER DA ELIMINARE
	printf("\n");			   // TEST DEL COUNTER DA ELIMINARE
	return output;
}

void manage_variabili(char *text)
{
	if (!text)
	{
		printf("Errore: il testo passato a manage_variabili è NULL.\n");
		return;
	}

	char *start = text; // Puntatore all'inizio della riga corrente
	char *end = NULL;	// Puntatore alla fine della riga corrente

	while ((end = strchr(start, '\n')) != NULL)
	{
		// Calcola la lunghezza della riga corrente
		size_t line_length = end - start;

		// Alloca memoria per la riga corrente e copia il contenuto
		char *line = malloc(line_length + 1);
		if (!line)
		{
			perror("Errore allocazione memoria");
			return;
		}
		strncpy(line, start, line_length);
		line[line_length] = '\0'; // Aggiungi il terminatore di stringa

		// Processa la riga corrente
		int count = 0;
		char **variables = get_variabili(line, &count);
		if (variables)
		{
			for (int i = 0; i < count; i++)
			{
				if (variables[i])
				{
					counters[1] += is_invalid(variables[i]);
					counters[0]++;
				}
			}
			free_tokens(variables, count); // Libera la memoria allocata per le variabili
		}

		free(line);		 // Libera la memoria allocata per la riga
		start = end + 1; // Passa alla riga successiva
	}

	// Gestione dell'ultima riga (se non termina con '\n')
	if (*start != '\0')
	{
		char *line = strdup(start);
		if (!line)
		{
			perror("Errore allocazione memoria");
			return;
		}

		int count = 0;
		char **variables = get_variabili(line, &count);
		if (variables)
		{
			for (int i = 0; i < count; i++)
			{
				if (variables[i])
				{
					counters[1] += is_invalid(variables[i]);
					counters[0]++;
				}
			}
			free_tokens(variables, count);
		}

		free(line);
	}
}
