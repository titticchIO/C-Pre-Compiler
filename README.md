# C Pre-Compiler

Breve pre-compilatore per file C che:
- risolve direttive `#include` includendo i file indicati;
- rimuove tutti i commenti;
- controlla nomi di variabili con identificatori non validi (es. `x-ray`, `two&four`, `5brothers`);
- produce file di output con codice modificato e statistiche di elaborazione.

## Caratteristiche
- Include ricorsivo dei file specificati con `#include` (cerca nella CWD).
- Rimozione di commenti `//` e `/* ... */`.
- Verifica degli identificatori nelle dichiarazioni di variabili (globali e locali).
- Produzione di statistiche (numero variabili controllate, errori, righe/commenti rimossi, dimensioni e righe dei file input/inclusi/output, ecc.).
- Interfaccia a riga di comando semplice e documentata.

## Assunzioni
- I file inclusi tramite `#include` si trovano nella current working directory.
- Il file di input contiene solo il blocco di codice della `main` (nessun'altra funzione).
- Le variabili locali sono dichiarate all'inizio di `main` in righe contigue; le variabili globali prima di `main` in righe contigue.
- I tipi di dato nelle dichiarazioni sono corretti.

## Requisiti
- GCC (per compilare).
- Sistema POSIX-like o Windows con tooling compatibile.
- Compilazione da riga di comando richiesta (es. `gcc`).

## Struttura del progetto
Il programma deve essere organizzato in almeno 3 file:
- `main.c` — entry point e parsing CLI.
- `precompiler.c/h` — funzioni principali (parsing, include, rimozione commenti, controllo identificatori).
- (eventuali) altri moduli per utilità, I/O e statistiche.

Si prediliga allocazione dinamica della memoria.

## Opzioni CLI
Il programma accetta tre parametri principali:

- `-i`, `--in <file>`    (obbligatorio) file di input contenente il codice C da processare  
- `-o`, `--out <file>`   (opzionale)  file di output; se omesso, l'output viene scritto su stdout  
- `-v`, `--verbose`      (opzionale)  abilita la stampa delle statistiche di elaborazione su stdout

Esempi:
- Processa e scrive su stdout:
    myPreCompiler nome_file_input.c
    oppure
    myPreCompiler -i nome_file_input.c

- Processa e scrive in file:
    myPreCompiler -i nome_file_input.c -o nome_file_output.c

- Con statistiche:
    myPreCompiler -v -i nome_file_input.c -o nome_file_output.c

Nota opzionale: le statistiche possono essere inviate su stderr per permettere la ridirezione separata del codice processato.

## Output e statistiche
Se `-o` è specificato, il codice processato viene scritto nel file indicato; altrimenti su stdout. Le statistiche (abilitate con `-v`) includono:
- numero di variabili controllate;
- numero di errori rilevati;
- per ogni errore: nome file e numero di riga;
- numero di righe di commento eliminate;
- numero di file inclusi;
- per il file di input: dimensione in byte e numero di righe (pre-processamento);
- per ogni file incluso: dimensione in byte e numero di righe (pre-processamento);
- numero di righe e dimensione dell'output.

## Errori gestiti
Il programma deve gestire e segnalare:
- errori nei parametri/argomenti CLI;
- errore di apertura file (input o file inclusi);
- errore di lettura (file vuoto o corrotto);
- errore di scrittura o chiusura file.

## Compilazione
Esempio minimo:
gcc -std=c11 -Wall -Wextra -o myPreCompiler main.c precompiler.c

(Adattare ai file effettivi del progetto.)

## Test e verifica
- Fornire un pool di file di test (inclusi dal docente).
- Preparare casi di test del gruppo che coprano:
    - include multipli e ricorsivi;
    - commenti multilinea e inline;
    - dichiarazioni globali e locali contigue;
    - nomi di variabili validi e non validi;
    - file mancanti o corrotti.
- Verificare output e statistiche; provare ridirezione stdout/stderr per separare codice e statistiche.

## Esempi d'uso rapidi
- Output su file e statistiche su stdout:
    myPreCompiler -v -i input.c -o output.c

- Output su stdout, statistiche su stderr (se implementato):
    myPreCompiler -v -i input.c 1>output.c 2>stats.txt
