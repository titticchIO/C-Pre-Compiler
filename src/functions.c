#include "header.h"

// Mattia
char *read_file(const char *to_read) // ritorna il contenuto del file da includere, oppure del file specificato
{
	char *start, *end, *content;
	char opening, closure;
	char filename[256];
	size_t length;
	FILE *file;
	long size;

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
		// riga di inclusione non individuata, leggo il file specificato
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
}

// Daniele
/*
1. Il primo carattere in un identificatore deve essere una lettera o
   underscore ( _ ) e può essere seguito solo da caratteri alfanumerici o
   underscore
2. Le parole chiave non possono essere utilizzate come identificatore
3. Gli identificatori non devono avere una lunghezza superiore a 31 caratteri
*/

// clang-format off
char *keywords[] = {"auto", "else", "long", "switch", "break", "enum", "register", "typedef", "case", "extern", "return",
    "union", "char", "float", "short", "unsigned", "const", "for", "signed", "void", "continue", "goto", "sizeof", "volatile",
    "default", "if", "static", "while", "do", "int", "struct", "_Packed", "double"};
// clang-format on

int keywords_len = sizeof(keywords) / sizeof(keywords[0]);

// Ritorna true se l'identificatore è una keyword riservata
bool is_keyword(char variabile[])
{
	for (int i = 0; i < keywords_len; i++)
		if (strcmp(keywords[i], variabile) == 0)
			return true;
	return false;
}

// Ritorna 1 se l'identificatore è invalido, 0 altrimenti
int is_invalid(char variabile[])
{
	if (isdigit(variabile[0]) || is_keyword(variabile) || strlen(variabile) > 31)
	{
		return 1;
	}

	for (int i = 0; i < strlen(variabile); i++)
		if (!(isalnum(variabile[i]) || variabile[i] == '_'))
			return 1;

	return 0;
}

// Isola l'identificatore
char *trim(const char *str)
{
	// Salta spazi e * iniziali
	while (isspace((unsigned char)*str) || *str == '*')
		str++;

	// Imposta end alla posizione di = se presente altrimenti alla fine
	const char *assign = strchr(str, '=');
	const char *end;
	if (assign != NULL)
	{
		// Se prima di = c'è +,*,/ o - end = assign-1
		if (*(assign - 1) == '+' || *(assign - 1) == '-' || *(assign - 1) == '/' || *(assign - 1) == '*')
			end = assign - 1;
		else
			end = assign;
	}
	else
	{
		end = str + strlen(str);
	}

	// Imposta end al primo carattere diverso da spazio ; { }

	while (end > str && strchr(" ;", *(end - 1)))
		end--;

	// Copia la stringa iniziale in result fino ad end
	size_t len = end - str;
	char *result = malloc(len + 1);
	if (!result)
		return NULL;

	strncpy(result, str, len);
	result[len] = '\0';

	// Cerca un pattern finale tipo [numeri] e rimuovilo
	size_t rlen = strlen(result);
	char *bracket_open = strrchr(result, '[');
	char *bracket_close = strrchr(result, ']');

	if (bracket_open && bracket_close && bracket_close > bracket_open)
	{
		// Controlla se tra le parentesi ci sono solo numeri
		bool all_digits = true;
		for (char *p = bracket_open + 1; p < bracket_close; p++)
		{
			if (!isdigit(*p))
			{
				all_digits = false;
				break;
			}
		}

		if (all_digits)
		{
			// Tronca la stringa prima della [
			*bracket_open = '\0';
		}
	}

	return result;
}

// Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
void replace(char *s, int start, int end)
{
	for (int i = start; i <= end; i++)
		s[i] = ' ';
}

// Elimina gli array dalla stringa
int discard_segment(char *s, char starter, char ending)
{
	char *start = strchr(s, starter);
	if (start == NULL)
		return 0;
	char *end = strchr(start + 1, ending);
	char *equals = strchr(s, '=');

	if (equals != NULL && start != NULL && end != NULL && start < end)
	{
		int start_idx = start - s;
		int end_idx = end - s;
		replace(s, start_idx, end_idx);
		return 1;
	}
	return 0;
}

// Estrae gli identificatori di variabili da una riga e li restituisce in un array
char **get_variabili(const char *riga, int *count)
{
	// Crea una copia della stringa (strtok modifica la stringa che gli viene passata)
	char *str = strdup(riga);
	if (!str)
		return NULL;

	// Crea un array di variabili
	int capacity = 10;
	int size = 0;
	char **variabili = malloc(capacity * sizeof(char *));
	if (!variabili)
	{
		free(str);
		return NULL;
	}

	char *open_parentesis = strchr(str, '(');
	char *equals = strchr(str, '=');
	/* Se la riga contiene parentesi aperte e chiuse
	e non contiene un uguale oppure contiene un uguale
	dopo la parentesi aperta non è una
	riga di dichiarazione di variabile */
	if (open_parentesis != NULL && strchr(str, ')') != NULL &&
		(equals == NULL || open_parentesis < equals))
	{
		// printf("Not a declaration! (1)\n");
		free(str);
		return NULL;
	}

	char *type = strtok(str, " ");
	const char *delim = ",";
	char *token = strtok(NULL, delim);
	if (token != NULL)
	{
		token = trim(token);
	}
	/* Se la riga rientra nei seguenti casi non è una riga di dichiarazione di variabili, ritorna NULL:
		- La prima parola è "return", "enum", "union" o "typedef"
		- La prima parola contiene "="
		- La seconda parola è NULL o vuota (inizia con "=")
	*/
	if (
		strcmp(type, "return") == 0 ||
		strcmp(type, "enum") == 0 ||
		strcmp(type, "union") == 0 ||
		strcmp(type, "typedef") == 0 ||
		strchr(type, '=') != NULL ||
		token == NULL ||
		strcmp(token, "") == 0)
	{
		// printf("Not a declaration! (2)\n");
		free(str);
		return NULL;
	}

	char *end = token + strlen(token);
	// Finchè non è finita la riga, imposta token al prossimo segmento fino a ','
	while (end > token && *end != ' ')
	{
		end--;
	}
	if (*end == ' ')
		token = end + 1;

	while (token != NULL)
	{
		// Se lo spazio nell'array è finito allocane altro
		if (size >= capacity)
		{
			capacity *= 2;
			variabili = realloc(variabili, capacity * sizeof(char *));
			if (!variabili)
				break;
		}
		// Elimina * e spazi dagli estremi del token
		char *trimmed = trim(token);
		if (trimmed)
			// Aggiungi il token all'array
			variabili[size++] = trimmed;
		// Passa al prossimo token
		token = strtok(NULL, delim);
	}

	free(str);
	*count = size;
	return variabili;
}
void free_tokens(char **tokens, int count)
{
	// Libera lo spazio occupato dall'array
	for (int i = 0; i < count; i++)
		free(tokens[i]);
	free(tokens);
}

void count_variables(char line[])
{
	// Remove whitespaces from the front and end of the line
	while (isspace((unsigned char)*line))
		line++;
	char *end = line + strlen(line) - 1;
	while (end > line && isspace((unsigned char)*end))
		end--;
	end[1] = '\0'; // Aggiungi il terminatore di stringa
	if (line[strlen(line) - 1] != ';')
	{
		return;
	}
	int vars = 0, errs = 0;
	int count = 0;
	char *partial;
	char *saveptr; // Puntatore per strtok_r

	// Crea una copia della linea per evitare di modificare l'originale
	char *line_copy = strdup(line);
	if (!line_copy)
	{
		fprintf(stderr, "Errore di allocazione memoria\n");
		return;
	}

	// Discard arrays and strings from the line
	while (discard_segment(line_copy, '{', '}'))
		;
	while (discard_segment(line_copy, '"', '"'))
		;

	// Usa strtok_r per tokenizzare la stringa
	partial = strtok_r(line_copy, ";", &saveptr);
	while (partial != NULL)
	{
		char **variables = get_variabili(partial, &count);
		for (int i = 0; i < count; i++)
		{
			printf("Riga: %s\n  ➤ Variabile %d: '%s' | %s\n", line, i + 1, variables[i],
				   is_invalid(variables[i]) ? "Invalida❌" : "Valida✅");
			counters[0]++;
			counters[1] += is_invalid(variables[i]);
		}
		free_tokens(variables, count);
		partial = strtok_r(NULL, ";", &saveptr);
	}
	// Libera la memoria allocata per la copia della linea
	free(line_copy);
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
		// printf("Riga: %s\n", line); // Stampa la riga corrente (per debug)
		// Processa la riga corrente
		count_variables(line);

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

		count_variables(line);

		free(line);
	}
}
// Flavio
bool detCommentsAllLine(char *stringa)
{
	int i = 0;
	while (stringa[i] == ' ')
		i++;
	if (stringa[i] == '/' && stringa[i + 1] == '/')
		return true;
	return false;
}

bool addCommentCounter()
{
	counters[2] += 1;
	return true;
}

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
