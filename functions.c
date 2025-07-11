#include "header.h"

struct Verbose verbose;
char *output = NULL;
int l_old = 0;
char **processed_files = NULL;
int processed_files_count = 0;

// Gestione file

// Legge gli argomenti della riga di comando e imposta le variabili globali
void read_args(int argc, char *argv[])
{
	switch (argc - 1)
	{
	case 0:
		// Nessun argomento passato: stampa errore e termina
		fprintf(stderr, "No arguments found\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n");
		exit(1);
		break;
	case 1:
		// Un solo argomento: se è "--in=<input>" lo assegna, altrimenti prende il valore come nome file input
		if (strncmp(argv[1], "--in=", 5) == 0)
			f_input = argv[1] + 5;
		else
			f_input = argv[1];
		break;
	case 2:
		// Due argomenti:
		// Se uno dei due è "-v", abilita verbose e l'altro è il file di input (anche "--in=<input>")
		if (strcmp(argv[1], "-v") == 0 || strcmp(argv[2], "-v") == 0)
		{
			char *file = (strcmp(argv[1], "-v") == 0) ? argv[2] : argv[1];
			verb = true;
			if (strncmp(file, "--in=", 5) == 0)
				f_input = file + 5;
			else
				f_input = file;
		}
		// Se il primo è "-i", il secondo è il file di input
		else if (strcmp(argv[1], "-i") == 0)
		{
			f_input = argv[2];
		}
		// Se sono nella forma "--in=<input>" e "--out=<output>", li assegna entrambi
		else if (strncmp(argv[1], "--in=", 5) == 0 && strncmp(argv[2], "--out=", 6) == 0)
		{
			f_input = argv[1] + 5;
			f_output = argv[2] + 6;
		}
		else if (strncmp(argv[2], "--in=", 5) == 0 && strncmp(argv[1], "--out=", 6) == 0)
		{
			f_input = argv[2] + 5;
			f_output = argv[1] + 6;
		}
		// Altrimenti, argomenti non validi
		else
		{
			fprintf(stderr, "Arguments not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n");
			exit(1);
		}
		break;
	default:
		// Più di due argomenti: ciclo su tutti e gestisco le varie opzioni
		for (int i = 1; i < argc; i++)
		{
			char *actual = argv[i];
			if (actual[0] == '-')
			{
				switch (actual[1])
				{
				case 'i':
					// "-i <input>": assegna il file di input
					if (strlen(actual) == 2 && i + 1 < argc)
					{
						if (f_input != NULL)
						{
							fprintf(stderr, "Input file can only be set once.\n");
							exit(1);
						}
						f_input = argv[++i];
					}
					else
					{ // Argomento non riconosciuto: errore
						fprintf(stderr, "Argument %s not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n", actual);
						exit(1);
					}
					break;
				case 'o':
					// "-o <output>": assegna il file di output
					if (strlen(actual) == 2 && i + 1 < argc)
					{
						if (f_output != NULL)
						{
							fprintf(stderr, "Output file can only be set once.\n");
							exit(1);
						}
						f_output = argv[++i];
					}
					else
					{ // Argomento non riconosciuto: errore
						fprintf(stderr, "Argument %s not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n", actual);
						exit(1);
					}
					break;
				case 'v':
					// "-v": abilita verbose
					if (strlen(actual) == 2)
						verb = true;
					else
					{ // Argomento non riconosciuto: errore
						fprintf(stderr, "Argument %s not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n", actual);
						exit(1);
					}
					break;
				case '-':
					// "--in=<input>", "--out=<output>", "--verbose"
					if (strncmp(actual, "--in=", 5) == 0)
					{
						if (f_input != NULL)
						{
							fprintf(stderr, "Input file can only be set once.\n");
							exit(1);
						}
						f_input = actual + 5;
					}
					else if (strncmp(actual, "--out=", 6) == 0)
					{
						if (f_output != NULL)
						{
							fprintf(stderr, "Output file can only be set once.\n");
							exit(1);
						}
						f_output = actual + 6;
					}
					else if (strcmp(actual, "--verbose") == 0)
						verb = true;
					break;
				default:
					// Argomento non riconosciuto: errore
					fprintf(stderr, "Argument %s not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n", actual);
					exit(1);
				}
			}
			else
			{
				// Argomento non valido (non inizia con '-'): errore
				fprintf(stderr, "Argument %s not valid.\nValid arguments: -i <input>, -o <output>, -v, --in=<input>, --out=<output>, --verbose\n", actual);
				exit(1);
			}
		}
	}
}

// Processa il file specificato e gestisce le inclusioni
void process_file(char *filename, bool first)
{
	// Estrai il nome del file dal path e controlla che l'estensione sia .c o .h
	char *basename = strrchr(filename, '/');
	if (basename == NULL)
	{
		basename = filename;
	}
	else
	{
		basename++;
	}
	const char *dot = strrchr(basename, '.');
	if (!dot || (strcmp(dot, ".c") != 0 && strcmp(dot, ".h") != 0))
	{
		fprintf(stderr, "File extension not supported: %s\n", basename);
		exit(-1);
	}
	if (is_in_processed_files(basename))
		return;
	add_to_processed_files(basename);

	char *file_text = read_file(filename);
	if (!file_text)
	{
		exit(-1);
	}
	manage_file(file_text, basename);
	free(file_text);
}

// Controlla se il file specificato è già stato processato
bool is_in_processed_files(const char *filename)
{
	for (int i = 0; i < processed_files_count; i++)
		if (strcmp(processed_files[i], filename) == 0)
			return true;
	return false;
}

// Aggiunge il file specificato alla lista dei file processati
void add_to_processed_files(const char *filename)
{
	char **temp = realloc(processed_files, (processed_files_count + 1) * sizeof(char *));
	if (temp == NULL)
	{
		perror("Failed to reallocate memory for processed files");
		return;
	}
	processed_files = temp;
	processed_files[processed_files_count++] = strdup(filename);
}

// Estrae il testo del file specificato
char *read_file(const char *to_read)
{
	char *content;
	FILE *file;
	long size;
	// Estrai il nome del file dal path e controlla che l'estensione sia .c o .h
	// Aggiorna qui
	file = fopen(to_read, "r");
	if (!file)
	{
		fprintf(stderr, "Error opening file: %s\n ", to_read);
		return NULL;
	}

	if (fseek(file, 0, SEEK_END) != 0)
	{
		perror("Error seeking in file");
		fclose(file);
		return NULL;
	}
	size = ftell(file);
	if (size == -1L)
	{
		perror("Error getting file size");
		fclose(file);
		return NULL;
	}
	rewind(file);

	content = calloc(size + 1, 1);
	if (!content)
	{
		if (fclose(file) != 0)
		{
			perror("Error closing the file");
		}
		return NULL;
	}

	fread(content, 1, size, file);
	if (ferror(file))
	{
		perror("Error reading the file");
		free(content);
		fclose(file);
		return NULL;
	}
	content[size] = '\0';
	if (fclose(file) != 0)
	{
		perror("Error closing the file");
	}
	return content;
}

// Gestisce il file specificato, rimuovendo i commenti e risolvendo le inclusioni e ritorna il testo processato
char *manage_file(char *original, char *filename)
{
	int bytes = strlen(original);
	int lines = 0, n_orig_line = 1;
	const char *start, *p, *pend;
	char line[1024];
	bool in_comment = false;
	size_t lennew = strlen(original);
	size_t size_needed_for_realloc = l_old + lennew + 1;

	if (output == NULL)
	{
		output = malloc(size_needed_for_realloc);
		output[0] = '\0';
	}
	else
	{
		output = realloc(output, size_needed_for_realloc);
	}
	l_old = size_needed_for_realloc;

	start = original;

	while ((p = strchr(start, '\n')) != NULL)
	{
		in_comment = manage_line(line, in_comment, start, p, &n_orig_line, filename);
		start = p + 1;
		n_orig_line++;
		lines++;
	}

	if (*start != '\0')
	{
		pend = start + strlen(start);
		in_comment = manage_line(line, in_comment, start, pend, &n_orig_line, filename);
		n_orig_line++;
		lines++;
	}
	if (verb)
		add_file_to_verbose(filename, bytes, lines);
	return output;
}

// Scrive il codice processato nel file di output
void write_in_output_file()
{
	FILE *file;
	file = fopen(f_output, "w");
	if (file == NULL)
	{
		perror("Error opening the file");
		return;
	}
	if (fprintf(file, "%s", output) < 0)
	{
		perror("Error writing to the file");
		if (fclose(file) != 0)
		{
			perror("Error closing the file");
		}
		return;
	}
	if (fclose(file) != 0)
	{
		perror("Error closing the file");
	}
}

// Gestione riga
bool manage_line(char *line, bool in_comment, const char *start, const char *p, int *n_orig_line, char *filename)
{
	int lenr = p - start;
	int i_cleaned = 0;
	char *line_copy, *include;
	char clean_line[1024] = {0};
	bool wrote_something = false, already_added = false;

	strncpy(line, start, lenr);
	line[lenr] = '\0';
	if (check_comment_line(line))
	{
		already_added = incr_comment_counter();
		return in_comment;
	}

	line_copy = strdup(line);
	while (discard_segment(line_copy, '"', '"'))
		;

	for (int i = 0; line[i] != '\0'; i++)
	{
		if (line_copy[i] == '/')
		{
			if (line_copy[i + 1] == '/')
			{
				if (!already_added)
					already_added = incr_comment_counter();
				break;
			}
			if (line_copy[i + 1] == '*')
			{
				if (!already_added)
					already_added = incr_comment_counter();
				in_comment = true;
			}
		}

		if (!in_comment)
		{
			clean_line[i_cleaned++] = line[i];
			wrote_something = true;
		}

		if (line_copy[i] == '/' && i > 0 && line_copy[i - 1] == '*')
		{
			if (!already_added)
				already_added = incr_comment_counter();
			in_comment = false;
		}
	}

	if (!in_comment)
	{
		if (wrote_something || strlen(line) == 0)
			clean_line[i_cleaned++] = '\n';
	}
	else if (!already_added)
	{
		already_added = incr_comment_counter();
	}

	include = extract_filename(line);
	if (include == NULL)
	{
		if (strlen(clean_line) != 0)
		{
			count_variables(clean_line, n_orig_line, filename);
			if (clean_line[strlen(clean_line) - 1] != '\n')
				clean_line[i_cleaned++] = '\n';
			strcat(output, clean_line);
			if (verb)
			{
				verbose.output_file_lines += 1;
			}
		}
	}
	else
	{
		if (!is_in_processed_files(include))
			process_file(include, false);
	}
	free(include);
	free(line_copy);
	return in_comment;
}

// Controlla se l'intera riga è un commento
bool check_comment_line(char *string)
{
	int i = 0;
	while (string[i] == ' ')
		i++;
	if (string[i] == '/' && string[i + 1] == '/')
		return true;
	return false;
}

// Elimina il segmento tra i caratteri starter e ending dalla stringa s
int discard_segment(char *s, char starter, char ending)
{
	int start_idx, end_idx;
	char *end, *equals;
	char *start = strchr(s, starter);

	if (start == NULL)
		return 0;
	end = strrchr(s, ending);
	equals = strchr(s, '=');

	if (equals != NULL && start != NULL && end != NULL && start < end)
	{
		start_idx = start - s;
		end_idx = end - s;
		replace(s, start_idx, end_idx);
		return 1;
	}
	return 0;
}

// Sostituisce l'intervallo [start, end] della stringa s con spazi vuoti
void replace(char *s, int start, int end)
{
	for (int i = start; i <= end; i++)
		s[i] = ' ';
}

// Estrae il nome del file da includere da una riga di inclusione
char *extract_filename(const char *to_read_row)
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

// Gestione variabili

// Conta le variabili in una riga e aggiorna i contatori in verbose
void count_variables(char line[], int *current_line_num, char *filename)
{
	char *line_copy = strdup(line);
	char *line_copy_orig = line_copy; // salva l'originale
	char *end, *partial;
	char **variables;
	int count = 0; // contatore delle variabili trovate
	char *saveptr; // Puntatore per strtok_r

	if (!line_copy)
	{
		fprintf(stderr, "Memory allocation error\n");
		return;
	}

	// Rimuovi gli spazi iniziali e finali dalla riga
	while (isspace((unsigned char)*line_copy))
		line_copy++;
	end = line_copy + strlen(line_copy) - 1;
	while (end > line_copy && isspace((unsigned char)*end) != 0)
		end--;
	end[1] = '\0';

	// Se la riga non termina con ;
	if (line_copy[strlen(line_copy) - 1] != ';')
	{
		char *discarded = NULL;
		char *temp_discard = discard_word(line_copy, &discarded);
		// Se è la definizione di una costante controllane l'identificatore
		if (discarded && strcmp(discarded, "#define") == 0)
		{
			handle_define(temp_discard, current_line_num, filename);
		}
		// Altrimenti ignora la riga
		free(discarded);
		free(temp_discard);
		free(line_copy_orig);
		return;
	}

	// Elimina array e stringhe dalla riga
	while (discard_segment(line_copy, '{', '}'))
		;
	while (discard_segment(line_copy, '"', '"'))
		;

	// Usa strtok_r per tokenizzare la stringa
	partial = strtok_r(line_copy, ";", &saveptr);
	while (partial != NULL)
	{
		// Estrae le variabili
		variables = get_variables(partial, &count);
		// Aggiorna la struct globale verbose
		for (int i = 0; i < count; i++)
		{
			verbose.variables_found++;
			// Se è invalida
			if (is_invalid(variables[i]))
			{
				// Aggiungila alle variabili invalide
				verbose.invalid_variables_count++;
				add_invalid_variable(filename, *current_line_num, variables[i]);
			}
			// Altrimenti
			else
			{
				// Alloca lo spazio per la nuova variabile valida
				verbose.valid_variables = realloc(verbose.valid_variables, (verbose.valid_variables_count + 1) * sizeof(char *));
				if (!verbose.valid_variables)
				{
					fprintf(stderr, "Errore di allocazione memoria\n");
					free_array(variables, count);
					free(line_copy_orig);
					return;
				}
				// Aggiungi la variabile alla lista
				verbose.valid_variables[verbose.valid_variables_count] = strdup(variables[i]);
				if (!verbose.valid_variables[verbose.valid_variables_count])
				{
					fprintf(stderr, "Errore di allocazione memoria\n");
					free_array(variables, count);
					free(line_copy_orig);
					return;
				}
				// Incrementa il contatore delle variabili valide
				verbose.valid_variables_count++;
			}
		}
		// Libera l'array di variabili
		free_array(variables, count);
		partial = strtok_r(NULL, ";", &saveptr);
	}
	free(line_copy_orig);
}

void handle_define(char *line, int *current_line_num, char *filename)
{
	char *line_copy = strdup(line);
	if (!line_copy)
		return;

	char *saveptr;
	// Estrae l'identificatore della costante, che è il primo token.
	char *constant = strtok_r(line_copy, " \t", &saveptr);

	if (constant != NULL)
	{
		verbose.variables_found++;
		// Se è invalida
		if (is_invalid(constant))
		{
			// Aggiungila alle variabili invalide
			verbose.invalid_variables_count++;
			add_invalid_variable(filename, *current_line_num, constant);
		}
		// Altrimenti
		else
		{
			// Alloca lo spazio per la nuova variabile valida
			verbose.valid_variables = realloc(verbose.valid_variables, (verbose.valid_variables_count + 1) * sizeof(char *));
			if (!verbose.valid_variables)
			{
				fprintf(stderr, "Errore di allocazione memoria\n");
				free(line_copy);
				return;
			}
			// Aggiungi la variabile alla lista
			verbose.valid_variables[verbose.valid_variables_count] = strdup(constant);
			if (!verbose.valid_variables[verbose.valid_variables_count])
			{
				fprintf(stderr, "Errore di allocazione memoria\n");
				free(line_copy);
				return;
			}
			// Incrementa il contatore delle variabili valide
			verbose.valid_variables_count++;
		}
	}
	free(line_copy);
}

// Estrae gli identificatori di variabili da una riga e li restituisce in un array
char **get_variables(char *line, int *count)
{
	char *str = strdup(line);
	if (!str)
		return NULL;
	// Crea un array dinamico per memorizzare le variabili
	int capacity = 10;
	int size = 0;
	char **variables = malloc(capacity * sizeof(char *));
	if (!variables)
	{
		free(str);
		return NULL;
	}
	// Se la riga contiene ( e ) senza un = prima di essi, non è una dichiarazione di variabili
	char *open_parentesis = strchr(str, '(');
	char *equals = strchr(str, '=');
	if (open_parentesis != NULL && strchr(str, ')') != NULL &&
		(equals == NULL || open_parentesis < equals))
	{
		free(str);
		free(variables);
		return NULL;
	}
	// Estrae la prima parola dalla riga
	char *first_space = strchr(str, ' ');
	if (!first_space)
	{
		free(str);
		free(variables);
		return NULL;
	}
	size_t first_word_len = first_space - str;
	char first_word[64];
	strncpy(first_word, str, first_word_len);
	first_word[first_word_len] = '\0';
	// Se è tra "return", "enum", "union" o "typedef" ignora la riga
	if (
		strcmp(first_word, "return") == 0 ||
		strcmp(first_word, "enum") == 0 ||
		strcmp(first_word, "union") == 0 ||
		strcmp(first_word, "typedef") == 0 ||
		strchr(first_word, '=') != NULL)
	{
		free(str);
		free(variables);
		return NULL;
	}

	// Cancella gli argomenti delle funzioni per rimuovere virgole indesiderate
	while (discard_segment(str, '(', ')'))
		;
	// Tokenizza la riga sulle virgole
	char *g_v_saveptr;
	char *token = strtok_r(str, ",", &g_v_saveptr);
	int first = true;
	// Itera sui token
	do
	{
		// Se trova "+=", "-=", "/=", "*=" ignora il token
		if (strstr(token, "+=") || strstr(token, "-=") || strstr(token, "/=") || strstr(token, "*="))
		{
			continue;
		}
		// Trimma il token
		char *trimmed = trim(token);
		if (!trimmed)
		{
			printf("Error while trimming");
			continue;
		}
		// Controlli aggiuntivi per il primo token
		if (first)
		{
			first = false;
			int base_types = 0;
			// Conta i tipi di base e li rimuove
			char *after_discard = discard_types(trimmed, &base_types);
			free(trimmed);
			trimmed = after_discard;
			// Se non sono stati trovati tipi di base
			if (base_types == 0)
			{

				// Controlla se l'intero token è una variabile trovata precedentemente
				if (already_found(trimmed))
				{
					free(trimmed);
					continue; // salta il token se è già stato trovato
				}
				// Altrimenti rimuovi la prima parola (il tipo custom)
				else
				{
					char *discarded = NULL;
					char *temp_discard = discard_word(trimmed, &discarded);
					if (discarded && strcmp(discarded, "}") == 0)
					{
						free(trimmed);
						free(temp_discard);
						free(discarded);
						continue;
					}
					char *temp_trim = trim(temp_discard);
					free(trimmed);
					free(temp_discard);
					free(discarded);
					trimmed = temp_trim;
				}
			}
			else
			{
				// Se sono stati trovati tipi di base, trimma nuovamente
				char *temp_trim = trim(trimmed);
				free(trimmed);
				trimmed = temp_trim;
			}
		}
		// Se non c'è spazio nell'array, alloca più spazio
		if (size >= capacity)
		{
			capacity *= 2;
			variables = realloc(variables, capacity * sizeof(char *));
			if (!variables)
				break;
		}
		// Aggiungi la variabile all'array
		if (strcmp(trimmed, "") != 0 && !already_found(trimmed))
			variables[size++] = trimmed;
		else
			free(trimmed);
	} while ((token = strtok_r(NULL, ",", &g_v_saveptr)) != NULL);

	free(str);
	*count = size;
	return variables;
}

// Estrae un identificatore da un token
char *trim(const char *str)
{
	char *result, *bracket_open, *bracket_close, *assign;
	const char *end;
	size_t rlen, len;
	// Crea una copia interna della stringa di input
	const char *start = str;
	// Salta spazi e * iniziali
	while (isspace((unsigned char)*start) || *start == '*')
		start++;

	// Imposta end alla posizione di = se presente altrimenti alla fine
	assign = strchr(start, '=');
	if (assign != NULL)
	{
		end = assign;
	}
	else
	{
		end = start + strlen(start);
	}

	// Imposta end al primo carattere diverso da spazio o ;
	while (end > start && strchr(" ;", *(end - 1)))
		end--;

	// Copia la stringa iniziale in result fino ad end
	len = end - start;
	result = malloc(len + 1);
	if (!result)
		return NULL;

	strncpy(result, start, len);
	result[len] = '\0';

	// Cerca un pattern finale tipo [dimensione] e rimuovilo
	bracket_open = strchr(result, '[');
	bracket_close = strchr(result, ']');
	if (bracket_open != NULL && bracket_close != NULL && bracket_open < bracket_close)
	{
		rlen = bracket_open - result;
		result[rlen] = '\0';
	}

	return result;
}

// elimina dalla riga la prima parola (compresi spazi iniziali e successivi alla parola)
char *discard_word(const char *line, char **discarded)
{
	if (!line)
		return NULL;

	const char *start = line;
	// Salta gli spazi iniziali
	while (*start && isspace((unsigned char)*start))
		start++;

	const char *end = start;
	// Trova la fine della prima parola
	while (*end && !isspace((unsigned char)*end))
		end++;

	// Alloca e copia la parola scartata solo se 'discarded' non è NULL
	if (discarded)
	{
		size_t discarded_len = end - start;
		if (discarded_len > 0)
		{
			*discarded = malloc(discarded_len + 1);
			if (*discarded)
			{
				strncpy(*discarded, start, discarded_len);
				(*discarded)[discarded_len] = '\0';
			}
		}
		else
		{
			*discarded = NULL; // Nessuna parola da scartare
		}
	}

	// Salta gli spazi dopo la parola
	while (*end && isspace((unsigned char)*end))
		end++;

	// Alloca e copia il resto della stringa
	char *rest = strdup(end);
	return rest;
}

// elimina le parole prima dell'identificatore dalla riga e conta i tipi eliminati, restituendone il conteggio
char *discard_types(const char *line, int *base_types)
{
	// clang-format off
	char *types[] = {"auto", "enum", "register", "typedef", "extern", "union", "char", "float", "short", "unsigned", "const", "signed", "void", "static", "int", "long", "struct", "_Packed", "double", "bool", "_Bool", "FILE", "time_t", "clock_t", "int8_t", "int16_t", "int32_t", "int64_t", "uintmax_t", "intmax_t"};
	// clang-format on
	size_t num_types = sizeof(types) / sizeof(types[0]);
	size_t word_len;
	int count = 0, is_type;
	char word[64], *first_non_type, *p, *word_start, *line_copy;
	char *result = NULL;

	line_copy = strdup(line);
	if (!line_copy)
		return NULL;

	p = line_copy;
	// Salta spazi iniziali
	while (*p && isspace((unsigned char)*p))
		p++;
	first_non_type = p;

	// Rimuovi solo i tipi base all'inizio
	while (*p)
	{
		// Trova la fine della prossima parola
		word_start = p;
		while (*p && !isspace((unsigned char)*p))
			p++;

		// Estrai la parola
		word_len = p - word_start;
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
			// Se è "struct" salta anche la parola sucessiva
			if (strcmp(word, "struct") == 0)
			{
				count++;
				char *result = discard_word(first_non_type, NULL);
				free(line_copy);
				return result;
			}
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

// Ritorna True se variable è già stata trovata
bool already_found(char *variable)
{
	char **invalid_variables = get_invalid_variables();
	// Controlla se l'intero token è una variabile trovata precedentemente
	bool found = (contains(verbose.valid_variables, verbose.valid_variables_count, variable) ||
				  contains(invalid_variables, verbose.invalid_variables_count, variable));
	free_array(invalid_variables, verbose.invalid_variables_count);
	return found;
}

// Controlla se la stringa s è già presente nell'array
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
// Ritorna gli identificatori non validi trovati
char **get_invalid_variables()
{
	if (verbose.invalid_variables_count == 0 || verbose.invalid_variables == NULL)
		return NULL;

	char **list = malloc(verbose.invalid_variables_count * sizeof(char *));
	if (!list)
		return NULL;

	for (int i = 0; i < verbose.invalid_variables_count; i++)
		list[i] = strdup(verbose.invalid_variables[i].identifier);

	return list;
}

// Ritorna 1 se l'identificatore è invalido, 0 altrimenti
int is_invalid(char variable[])
{
	if (isdigit(variable[0]) || is_keyword(variable) || strlen(variable) > 31 || strlen(variable) == 0)
	{
		return 1;
	}

	for (int i = 0; i < strlen(variable); i++)
		if (!(isalnum(variable[i]) || variable[i] == '_'))
			return 1;

	return 0;
}

// Ritorna true se l'identificatore è una keyword riservata
bool is_keyword(char variable[])
{
	// clang-format off
	char *keywords[] = {"auto", "else", "long", "switch", "break", "enum", "register", "typedef", "case", "extern", "return", "union", "char", "float", "short", "unsigned", "const", "for", "signed", "void", "continue", "goto", "sizeof", "volatile", "default", "if", "static", "while", "do", "int", "struct", "_Packed", "double"};
	// clang-format on

	int keywords_len = sizeof(keywords) / sizeof(keywords[0]);
	// confronta variabile con ogni keyword
	for (int i = 0; i < keywords_len; i++)
		if (strcmp(keywords[i], variable) == 0)
			return true;
	return false;
}

// Libera lo spazio occupato dall'array
void free_array(char **tokens, int count)
{
	for (int i = 0; i < count; i++)
		free(tokens[i]);
	free(tokens);
}

// Aggiunge il file specificato alla lista dei file processati
void add_file_to_verbose(char *filename, int size, int lines)
{
	struct File_sizes *temp = realloc(verbose.file_sizes, (verbose.files_included + 1) * sizeof(struct File_sizes));
	if (temp == NULL)
	{
		perror("Failed to reallocate memory for verbose file sizes");
		return;
	}
	verbose.file_sizes = temp;
	verbose.file_sizes[verbose.files_included].name = strdup(filename);
	verbose.file_sizes[verbose.files_included].bytes = size;
	verbose.file_sizes[verbose.files_included].lines = lines;
	verbose.files_included++;
}

// Incrementa il contatore dei commenti eliminati
bool incr_comment_counter()
{
	if (verb)
		verbose.comments_deleted++;
	return true;
}

// Aggiunge la variabile invalida alla struct verbose
void add_invalid_variable(char *filename, int current_line_num, char *variable)
{
	struct Error *temp = realloc(verbose.invalid_variables, (n_errors + 1) * sizeof(struct Error));
	if (temp == NULL)
	{
		perror("Failed to reallocate memory for invalid variables");
		return;
	}
	verbose.invalid_variables = temp;
	verbose.invalid_variables[n_errors].filename = strdup(filename); // alloca e copia la stringa
	verbose.invalid_variables[n_errors].line_num = current_line_num;
	verbose.invalid_variables[n_errors].identifier = strdup(variable); // alloca e copia la stringa
	n_errors++;
}

// Stampa le statistiche nel verbose
void print_verbose()
{
	// Buffer grande per contenere tutto il verbose
	size_t bufsize = 8192;
	char *buffer = malloc(bufsize);
	if (!buffer)
		return;
	buffer[0] = '\0';

	// Scrivi le statistiche principali
	if (snprintf(buffer + strlen(buffer), bufsize - strlen(buffer),
				 "Verbose:\n"
				 "\t🖊 Comment lines deleted: %d\n"
				 "\t✅ Variables found: %d\n"
				 "\t❌ Invalid variables: %d\n"
				 "\t⬅️  Input file size: %d bytes, %d lines\n"
				 "\t➡️  Output size: %d bytes, %d lines\n"
				 "\t📋 %d files included:\n",
				 verbose.comments_deleted,
				 verbose.variables_found,
				 verbose.invalid_variables_count,
				 verbose.file_sizes[verbose.files_included - 1].bytes,
				 verbose.file_sizes[verbose.files_included - 1].lines,
				 verbose.output_file_bytes,
				 verbose.output_file_lines,
				 (verbose.files_included - 1)) < 0)
	{
		fprintf(stderr, "Error writing to buffer\n");
		free(buffer);
		return;
	}
	//  File inclusi (se ce ne sono)
	if (verbose.files_included > 0)
	{
		for (int i = 0; i < verbose.files_included - 1; i++)
		{
			if (snprintf(buffer + strlen(buffer), bufsize - strlen(buffer),
						 "\t\t%s: %d bytes, %d lines\n",
						 verbose.file_sizes[i].name,
						 verbose.file_sizes[i].bytes,
						 verbose.file_sizes[i].lines) < 0)
			{
				fprintf(stderr, "Error writing to buffer\n");
				free(buffer);
				return;
			}
		}
	}

	// Variabili invalide (se presenti)
	if (verbose.invalid_variables && verbose.invalid_variables_count > 0)
	{
		if (snprintf(buffer + strlen(buffer), bufsize - strlen(buffer), "\t🚫 Invalid Variables:\n") < 0)
		{
			fprintf(stderr, "Error writing to buffer\n");
			free(buffer); // Libera la memoria allocata
			return;		  // Termina la funzione
		}
		for (int i = 0; i < verbose.invalid_variables_count; i++)
		{
			if (snprintf(buffer + strlen(buffer), bufsize - strlen(buffer),
						 "\t\tError %d:\n"
						 "\t\t\tIdentifier: %s\n"
						 "\t\t\tFile: %s\n"
						 "\t\t\tLine: %d\n",
						 i + 1,
						 verbose.invalid_variables[i].identifier,
						 verbose.invalid_variables[i].filename,
						 verbose.invalid_variables[i].line_num) < 0)
			{
				fprintf(stderr, "Error writing to buffer\n");
				free(buffer);
				return;
			}
		}
	}

	// Stampa tutto in una sola volta
	fprintf(stderr, "%s", buffer);
	free(buffer);
}

// Libera le risorse del verbose
void free_verbose()
{
	for (int i = 0; i < verbose.files_included; i++)
	{
		free(verbose.file_sizes[i].name);
	}
	free(verbose.file_sizes);
	for (int i = 0; i < verbose.invalid_variables_count; i++)
	{
		free(verbose.invalid_variables[i].filename);
		free(verbose.invalid_variables[i].identifier);
	}
	free(verbose.invalid_variables);
	free_array(verbose.valid_variables, verbose.valid_variables_count);
}