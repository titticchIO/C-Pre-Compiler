#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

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
// Controlla se la stringa s è già presente nell'array
bool contains(char **array, char *s)
{
	for (int i = 0; array[i] != NULL; i++)
	{
		if (strcmp(array[i], s) == 0)
			return true;
	}
	return false;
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

	char *type = strtok(riga, " ");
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

	// Estrai il primo token
	token = trim(strtok(str, delim));
	// Controlla se ci sono dei tipi base
	int base_types = discard_types(token);
	if (base_types == 0)
	{
		/* Controlla se il token è già presente nell'array
			if (contains(verbose.variables, token)){
				printf("Already in variables!\n");
				free(str);
				return NULL;
			}else{
				//Rimuovi la prima parola
				discard_word(token);
			} */
	}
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
	// Crea una copia della linea per evitare di modificare l'originale
	char *line_copy = strdup(line);
	if (!line_copy)
	{
		fprintf(stderr, "Errore di allocazione memoria\n");
		return;
	}
	// Remove whitespaces from the front and end of the line
	while (isspace((unsigned char)*line_copy))
		line_copy++;
	char *end = line_copy + strlen(line_copy) - 1;
	while (end > line_copy && isspace((unsigned char)*end) != 0)
		end--;
	end[1] = '\0'; // Aggiungi il terminatore di stringa

	if (line_copy[strlen(line_copy) - 1] != ';')
	{
		return;
	}
	int vars = 0, errs = 0;
	int count = 0;
	char *partial;
	char *saveptr; // Puntatore per strtok_r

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
			vars++;
			errs += is_invalid(variables[i]);
		}
		free_tokens(variables, count);
		partial = strtok_r(NULL, ";", &saveptr);
	}

	printf("Vars: %d\nErrs: %d\n", vars, errs);
}

void process_file(char *filename)
{
	/*
	char* file_text;
	char* noComments;
	int *filesize=file_size(filename);
	verbose.input_file_bytes=filesize[1];
	verbose.input_file_lines=filesize[0];
	char* file_text=read_file(filename)
	if (!file_text){
		printf("Errore nella lettura del file %s", filename);
		exit(-1);
	}
	char *noComments=manageComments(testo, filename);
	*/
}

int test()
{
	char riga[] = "if (a > b) return a;";
	/* "int somma(int a, int b);" */
	int count = 0;
	char **result = get_variabili(riga, &count);

	for (int i = 0; i < count; i++)
	{
		printf("Variabile %d: %s, invalida= %d\n", i, result[i], is_invalid(result[i]));
	}
	free_tokens(result, count);
}