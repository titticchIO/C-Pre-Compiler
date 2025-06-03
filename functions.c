#include "header.h"
#include <malloc.h>

char *output = NULL;
int iOutput = 0;
int lenOld = 0;

// Mattia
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
		printf("Impossibile aprire il file %s.\n", to_read);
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
	int c;
	int rows = 0;
	long size;
	FILE *file;

	file = fopen(filename, "r");
	if (!file)
	{
		// printf("Impossibile aprire il file %s.\n", file);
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
// elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
char *discard_word(const char *line)
{
	char *line_copy = strdup(line);
	if (!line_copy)
		return NULL;
	char *token = strtok(line_copy, " \t");
	if (token != NULL)
	{
		char *rest = strtok(NULL, "");
		if (rest != NULL)
		{
			while (*rest == ' ' || *rest == '\t')
				rest++;
			memmove(line_copy, rest, strlen(rest) + 1);
		}
		else
		{
			line_copy[0] = '\0';
		}
	}
	return line_copy; // nuova stringa modificata
}
// elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio
char *discard_types(const char *line, int *base_types)
{
	char *keywords[] = {"else", "long", "switch", "break", "case", "return", "for", "continue",
						"goto", "sizeof", "volatile", "default", "if", "while", "do"};
	size_t num_keywords = sizeof(keywords) / sizeof(keywords[0]);

	char *types[] = {"auto", "enum", "register", "typedef", "extern", "union", "char", "float", "short",
					 "unsigned", "const", "signed", "void", "static", "int", "long", "struct", "_Packed", "double", "bool",
					 "_Bool", "FILE", "time_t", "clock_t", "int8_t", "int16_t", "int32_t", "int64_t", "uintmax_t", "intmax_t"};
	size_t num_types = sizeof(types) / sizeof(types[0]);

	int count = 0;
	char *line_copy = strdup(line);
	if (!line_copy)
		return NULL;
	char *d_t_saveptr;
	while (1)
	{
		char *token = strtok_r(line_copy, " \t", &d_t_saveptr);
		if (!token)
			break;

		int is_type = 0, is_keyword = 0;
		for (size_t i = 0; i < num_types; i++)
			if (strcmp(token, types[i]) == 0)
				is_type = 1;
		for (size_t i = 0; i < num_keywords; i++)
			if (strcmp(token, keywords[i]) == 0)
				is_keyword = 1;

		char *next = strtok_r(NULL, "", &d_t_saveptr);
		if (is_type)
		{
			count++;
			if (next)
			{
				while (*next == ' ' || *next == '\t')
					next++;
				memmove(line_copy, next, strlen(next) + 1);
			}
			else
			{
				line_copy[0] = '\0';
			}
		}
		else if (is_keyword)
		{
			if (next)
			{
				while (*next == ' ' || *next == '\t')
					next++;
				memmove(line_copy, next, strlen(next) + 1);
			}
			else
			{
				line_copy[0] = '\0';
			}
		}
		else
		{
			break;
		}
	}
	char *end = strpbrk(line_copy, " =;\t\n");
	if (end != NULL)
		*end = '\0';
	*base_types = count;
	return line_copy; // nuova stringa modificata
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
	// Crea una copia interna della stringa di input
	const char *start = str;
	// Salta spazi e * iniziali
	while (isspace((unsigned char)*start) || *start == '*')
		start++;

	// Imposta end alla posizione di = se presente altrimenti alla fine
	const char *assign = strchr(start, '=');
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
		end = start + strlen(start);
	}

	// Imposta end al primo carattere diverso da spazio ; { }
	while (end > start && strchr(" ;", *(end - 1)))
		end--;

	// Copia la stringa iniziale in result fino ad end
	size_t len = end - start;
	char *result = malloc(len + 1);
	if (!result)
		return NULL;

	strncpy(result, start, len);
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

// Controlla se la stringa s è già presente nell'array (usando la dimensione)
bool contains(char **array, int count, char *s)
{
	if (array != NULL && s != NULL)
	{
		for (int i = 0; i < count; i++)
		{
			if (array[i] && strcmp(array[i], s) == 0)
				return true;
		}
	}
	return false;
}

char **get_invalid_variables()
{
	if (verbose.invalid_variables_count == 0 || verbose.invalid_variables == NULL)
		return NULL;

	char **list = malloc(verbose.invalid_variables_count * sizeof(char *));
	if (!list)
		return NULL;

	for (int i = 0; i < verbose.invalid_variables_count; i++)
		list[i] = strdup(verbose.invalid_variables[i].identificatore);

	return list;
}
// Estrae gli identificatori di variabili da una riga e li restituisce in un array
char **get_variabili(char *riga, int *count)
{
	char *str = strdup(riga);
	if (!str)
		return NULL;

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
	if (open_parentesis != NULL && strchr(str, ')') != NULL &&
		(equals == NULL || open_parentesis < equals))
	{
		free(str);
		free(variabili);
		return NULL;
	}

	char *type_end = strchr(str, ' ');
	if (!type_end)
	{
		free(str);
		free(variabili);
		return NULL;
	}
	size_t type_len = type_end - str;
	char type[64];
	strncpy(type, str, type_len);
	type[type_len] = '\0';

	if (
		!type ||
		strcmp(type, "return") == 0 ||
		strcmp(type, "enum") == 0 ||
		strcmp(type, "union") == 0 ||
		strcmp(type, "typedef") == 0 ||
		strchr(type, '=') != NULL)
	{
		free(str);
		free(variabili);
		return NULL;
	}

	char *g_v_saveptr;
	char *token = strtok_r(str, ",", &g_v_saveptr);
	int first = true;
	do
	{
		char *trimmed = trim(token);
		if (!trimmed)
		{
			printf("Error while trimming");
			continue;
		}
		if (first)
		{
			first = false;
			int base_types = 1;
			trimmed = discard_types(trimmed, &base_types);
			if (base_types == 0)
			{
				if (contains(verbose.valid_variables, verbose.valid_variables_count, trimmed) ||
					contains(get_invalid_variables(), verbose.invalid_variables_count, trimmed))
				{
					free(str);
					free(variabili);
					return NULL;
				}
				else
				{
					trimmed = trim(discard_word(trimmed));
				}
			}
			else
			{
				// Se sono stati trovati tipi, mantieni la stringa così com'è
				trimmed = trim(trimmed);
			}
		}

		if (size >= capacity)
		{
			capacity *= 2;
			variabili = realloc(variabili, capacity * sizeof(char *));
			if (!variabili)
				break;
		}
		variabili[size++] = trimmed;
	} while ((token = strtok_r(NULL, ",", &g_v_saveptr)) != NULL);

	free(str);
	*count = size;
	return variabili;
}
/*
// Inizio parsing variabili
	int base_types = 0;
	char *token = strtok(line_copy, ",");
	int found = 0;

	while (token) {
		char *trimmed = trim(token);
		if (!trimmed) {
			token = strtok(NULL, ",");
			continue;
		}

		if (found == 0) {
			// Primo token: rimuovi tipi
			char *no_types = discard_types(trimmed, &base_types);
			free(trimmed);
			if (!no_types) {
				token = strtok(NULL, ",");
				continue;
			}

			if (base_types == 0) {
				if (contains(variabili, *count, no_types)) {
					free(no_types);
					free(line_copy);
					for (int i = 0; i < *count; i++)
						free(variabili[i]);
					free(variabili);
					return NULL;
				}
				char *no_word = discard_word(no_types);
				free(no_types);
				trimmed = trim(no_word);
				free(no_word);
			} else {
				trimmed = no_types;
			}
		}

		if (*count >= capacity) {
			capacity *= 2;
			char **temp = realloc(variabili, capacity * sizeof(char *));
			if (!temp) {
				free(trimmed);
				break;
			}
			variabili = temp;
		}

		variabili[*count] = trimmed;
		(*count)++;
		found++;
		token = strtok(NULL, ",");
	}

	free(line_copy);
	return variabili;
}
 */

void free_tokens(char **tokens, int count)
{
	// Libera lo spazio occupato dall'array
	for (int i = 0; i < count; i++)
		free(tokens[i]);
	free(tokens);
}

void count_variables(char line[], int *nRigaOrig, char *nomeFile)
{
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
		// free(line_copy);
		return;
	}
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
			verbose.variables_found++;
			// printf("%s\n", nomeFile);
			// printf("%d\n", *nRigaOrig);
			// printf("Riga: %s\n  ➤ Variabile %d: '%s' | %s\n", line, i + 1, variables[i],
			// 	   is_invalid(variables[i]) ? "Invalida❌" : "Valida✅");
			if (is_invalid(variables[i]))
			{
				verbose.invalid_variables_count++;
				addErrore(nomeFile, *nRigaOrig, variables[i]);
			}
			else
			{
				// Aggiungi variables[i] a verbose.variables
				verbose.valid_variables = realloc(verbose.valid_variables, (verbose.valid_variables_count + 1) * sizeof(char *));
				if (!verbose.valid_variables)
				{
					fprintf(stderr, "Errore di allocazione memoria\n");
					free_tokens(variables, count);
					free(line_copy);
					return;
				}
				verbose.valid_variables[verbose.valid_variables_count] = strdup(variables[i]);
				if (!verbose.valid_variables[verbose.valid_variables_count])
				{
					fprintf(stderr, "Errore di allocazione memoria\n");
					free_tokens(variables, count);
					free(line_copy);
					return;
				}
				verbose.valid_variables_count++;
			}
		}
		free_tokens(variables, count);
		partial = strtok_r(NULL, ";", &saveptr);
	}
}

void process_file(char *filename, bool first)
{
	char *file_text;
	char *noComments;
	int *filesize = file_size(filename);
	file_text = read_file(filename);
	if (!file_text)
	{
		printf("Errore nella lettura del file %s", filename);
		exit(-1);
	}
	noComments = manageFile(file_text, filename);
}

void addFile(char *fileName, int size, int lines)
{
	verbose.file_sizes = realloc(verbose.file_sizes, (verbose.files_included + 1) * sizeof(struct File_sizes));
	verbose.file_sizes[verbose.files_included].name = strdup(fileName);
	verbose.file_sizes[verbose.files_included].bytes = size;
	verbose.file_sizes[verbose.files_included].lines = lines;
	verbose.files_included++;
}

// Flavio

void addErrore(char *nomeFile, int nRigaOrig, char *variable)
{
	verbose.invalid_variables = realloc(verbose.invalid_variables, (nErrori + 1) * sizeof(struct Errore));
	verbose.invalid_variables[nErrori].nomeFile = strdup(nomeFile); // alloca e copia la stringa
	verbose.invalid_variables[nErrori].numeroRiga = nRigaOrig;
	verbose.invalid_variables[nErrori].identificatore = strdup(variable); // alloca e copia la stringa
	nErrori++;
}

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
	if (verb)
		verbose.comments_deleted++;
	return true;
}

bool manageLine(char *riga, bool inComment, const char *start, const char *p, int *nRigaOrig, char *nomeFile)
{
	bool alreadyAdded = false;
	int lenr = p - start;
	strncpy(riga, start, lenr);
	riga[lenr] = '\0'; // aggiungi terminatore

	if (detCommentsAllLine(riga))
	{
		alreadyAdded = addCommentCounter();
		return inComment;
	}

	char *line_copy = strdup(riga);
	char rigaPulita[1024] = {0}; // buffer temporaneo per la riga senza commenti
	int iPulita = 0;
	bool wroteSomething = false;
	while (discard_segment(line_copy, '"', '"'))
		;

	for (int i = 0; riga[i] != '\0'; i++)
	{
		if (line_copy[i] == '/')
		{
			if (line_copy[i + 1] == '/')
			{
				if (!alreadyAdded)
					alreadyAdded = addCommentCounter();
				break;
			}
			if (line_copy[i + 1] == '*')
			{
				if (!alreadyAdded)
					alreadyAdded = addCommentCounter();
				inComment = true;
			}
		}

		if (!inComment)
		{
			rigaPulita[iPulita++] = riga[i];
			wroteSomething = true;
		}

		if (line_copy[i] == '/' && i > 0 && line_copy[i - 1] == '*')
		{
			if (!alreadyAdded)
				alreadyAdded = addCommentCounter();
			inComment = false;
		}
	}

	// Se non siamo in commento e abbiamo scritto qualcosa, aggiungi newline
	if (!inComment)
	{
		if (wroteSomething || strlen(riga) == 0)
			rigaPulita[iPulita++] = '\n';
	}
	else if (!alreadyAdded)
	{
		alreadyAdded = addCommentCounter();
	}

	char *include = read_include_filename(riga);
	if (include == NULL)
	{
		if (strlen(rigaPulita) != 0)
		{
			count_variables(rigaPulita, nRigaOrig, nomeFile);
			int lOutput = strlen(output);
			strcat(output, rigaPulita);
			if (verb)
				verbose.output_file_lines += 1;
		}
	}
	else
	{

		int *sizes = file_size(include);
		// addFile(include, sizes[1], sizes[0]);
		process_file(include, false);
	}
	return inComment;
}

char *manageFile(char *originale, char *nomeFile)
{
	int bytes = strlen(originale);
	int lines = 0;
	size_t lennew = strlen(originale); // prendo la lunghezza della stringa originale
	size_t size_needed_for_realloc = lenOld + lennew + 1;
	if (output == NULL)
	{
		output = malloc(size_needed_for_realloc); // alloco spazio per la nuova stringa
		output[0] = '\0';						  // inizializzo la stringa a vuota
	}
	else
	{
		output = realloc(output, size_needed_for_realloc); // alloco al massimo spazio dell'originale + 1
	}
	lenOld = size_needed_for_realloc;

	const char *start = originale;
	const char *p;
	char riga[1024]; // buffer per contenere una riga

	bool inComment = false; // indica se stiamo all'interno dei commenti
	int nRigaOrig = 1;

	while ((p = strchr(start, '\n')) != NULL)
	{
		inComment = manageLine(riga, inComment, start, p, &nRigaOrig, nomeFile);
		start = p + 1;
		nRigaOrig++;
		lines++;
	}

	// Gestione dell'ultima riga (se non termina con '\n')
	if (*start != '\0')
	{
		const char *pend = start + strlen(start);
		inComment = manageLine(riga, inComment, start, pend, &nRigaOrig, nomeFile);
		nRigaOrig++;
		lines++;
	}
	if (verb)
		addFile(nomeFile, bytes, lines);
	return output;
}

void printVerbose()
{
	fprintf(stderr, "Verbose:\n");
	fprintf(stderr, "\tcomments_deleted: %d\n", verbose.comments_deleted);
	fprintf(stderr, "\tvariables_found: %d\n", verbose.variables_found);
	fprintf(stderr, "\tinvalid_variables: %d\n", verbose.invalid_variables_count);
	fprintf(stderr, "\tinput_file_bytes: %d\n", verbose.file_sizes[verbose.files_included - 1].bytes);
	fprintf(stderr, "\tinput_file_lines: %d\n", verbose.file_sizes[verbose.files_included - 1].lines);
	fprintf(stderr, "\toutput_file_bytes: %d\n", verbose.output_file_bytes);
	fprintf(stderr, "\toutput_file_lines: %d\n", verbose.output_file_lines);
	fprintf(stderr, "\tfiles_included: %d\n", verbose.files_included - 1);
	if (verbose.files_included > 0)
	{

		for (int i = 0; i < verbose.files_included - 1; i++)
		{
			fprintf(stderr, "\t\t%s: %d bytes, %d lines\n", verbose.file_sizes[i].name, verbose.file_sizes[i].bytes, verbose.file_sizes[i].lines);
		}
	}
	if (verbose.invalid_variables && verbose.invalid_variables_count > 0)
	{
		fprintf(stderr, "\tInvalid Variables:\n");
		for (int i = 0; i < verbose.invalid_variables_count; i++)
		{
			fprintf(stderr, "\tError %d:\n", i + 1);
			fprintf(stderr, "\t\tIdentifier: %s\n", verbose.invalid_variables[i].identificatore);
			fprintf(stderr, "\t\tFile: %s\n", verbose.invalid_variables[i].nomeFile);
			fprintf(stderr, "\t\tLine: %d\n", verbose.invalid_variables[i].numeroRiga);
		}
	}
}

void init_verbose()
{
	verbose.comments_deleted = 0;
	verbose.variables_found = 0;
	verbose.valid_variables = NULL;
	verbose.invalid_variables_count = 0;
	verbose.invalid_variables = NULL;
	verbose.input_file_bytes = 0;
	verbose.input_file_lines = 0;
	verbose.output_file_bytes = 0;
	verbose.output_file_lines = 0;
	verbose.files_included = 0;
	verbose.file_sizes = NULL;
}

bool leggi_args(int argv, char *args[])
{
	for (int i = 0; i < argv; i++)
	{
		char *attuale = args[i];
		// printf("%s\n", attuale);
		if (strcmp(attuale, "-i") == 0)
			fInput = args[i + 1]; //-i
		else if (strstr(attuale, "--in") != NULL)
		{ //--in
			char *valore = strchr(attuale, '=');
			if (valore && *(valore + 1) != '\0')
			{
				fInput = valore + 1;
			}
		}
		else if (strcmp(attuale, "-o") == 0)
			fOutput = args[i + 1];

		else if (strstr(attuale, "--out") != NULL)
		{ //--out
			char *valore = strchr(attuale, '=');
			if (valore && *(valore + 1) != '\0')
			{
				fOutput = valore + 1;
			}
		}

		else if (strcmp(attuale, "-v") == 0 || strcmp(attuale, "--verbose") == 0)
			verb = true;
	}
	return verb;
}

void addDimOutput()
{
	if (verb)
		verbose.output_file_bytes = strlen(output);
}
