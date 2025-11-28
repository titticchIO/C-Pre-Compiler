# myPreCompiler

Brief pre-compiler for C files that:
- resolves `#include` directives by including the indicated files;
- removes all comments;
- checks variable names with invalid identifiers (e.g., `x-ray`, `two&four`, `5brothers`);
- produces an output file with modified code and processing statistics.

## Features
- Recursive inclusion of files specified with `#include` (searches in the CWD).
- Removal of `//` and `/* ... */` comments.
- Verification of identifiers in variable declarations (global and local).
- Production of statistics (number of variables checked, errors, lines/comments removed, sizes and lines of input/included/output files, etc.).
- Simple and documented command-line interface.

## Assumptions
- Files included via `#include` are located in the current working directory.
- The input file contains only the `main` code block (no other functions).
- Local variables are declared at the beginning of `main` in contiguous lines; global variables before `main` in contiguous lines.
- Data types in declarations are correct.

## Requirements
- GCC (to compile).
- POSIX-like system or Windows with compatible tooling.
- Command-line compilation required (e.g., `gcc`).

## Project Structure
The program must be organized into at least 3 files:
- `main.c` — entry point and CLI parsing.
- `precompiler.c/h` — main functions (parsing, include, comment removal, identifier check).
- (optional) other modules for utilities, I/O, and statistics.

Dynamic memory allocation is preferred.

## CLI Options
The program accepts three main parameters:

- `-i`, `--in <file>`    (mandatory) input file containing the C code to process
- `-o`, `--out <file>`   (optional)  output file; if omitted, output is written to stdout
- `-v`, `--verbose`      (optional)  enables printing of processing statistics to stdout

Examples:
- Process and write to stdout:
    myPreCompiler input_filename.c
    or
    myPreCompiler -i input_filename.c

- Process and write to file:
    myPreCompiler -i input_filename.c -o output_filename.c

- With statistics:
    myPreCompiler -v -i input_filename.c -o output_filename.c

Optional note: statistics can be sent to stderr to allow separate redirection of the processed code.

## Output and Statistics
If `-o` is specified, the processed code is written to the indicated file; otherwise to stdout. Statistics (enabled with `-v`) include:
- number of variables checked;
- number of errors detected;
- for each error: filename and line number;
- number of comment lines removed;
- number of included files;
- for the input file: size in bytes and number of lines (pre-processing);
- for each included file: size in bytes and number of lines (pre-processing);
- number of lines and size of the output.

## Handled Errors
The program must handle and report:
- errors in CLI parameters/arguments;
- file opening error (input or included files);
- reading error (empty or corrupt file);
- file writing or closing error.

## Compilation
Minimal example:
gcc -std=c11 -Wall -Wextra -o myPreCompiler main.c precompiler.c

(Adapt to actual project files.)

## Testing and Verification
- Provide a pool of test files (included by the instructor).
- Prepare group test cases covering:
    - multiple and recursive includes;
    - multiline and inline comments;
    - contiguous global and local declarations;
    - valid and invalid variable names;
    - missing or corrupt files.
- Verify output and statistics; try stdout/stderr redirection to separate code and statistics.

## Quick Usage Examples
- Output to file and statistics to stdout:
    myPreCompiler -v -i input.c -o output.c

- Output to stdout, statistics to stderr (if implemented):
    myPreCompiler -v -i input.c 1>output.c 2>stats.txt

## Final Notes
- The code must be modular (main + functions), with appropriate headers.
- During the exam, compile and verify with gcc from the command line.

License: specify as desired in the repository (e.g., MIT).
``<!-- filepath: c:\Users\Universitá\Desktop\git.md -->
# myPreCompiler

Brief pre-compiler for C files that:
- resolves `#include` directives by including the indicated files;
- removes all comments;
- checks variable names with invalid identifiers (e.g., `x-ray`, `two&four`, `5brothers`);
- produces an output file with modified code and processing statistics.

## Features
- Recursive inclusion of files specified with `#include` (searches in the CWD).
- Removal of `//` and `/* ... */` comments.
- Verification of identifiers in variable declarations (global and local).
- Production of statistics (number of variables checked, errors, lines/comments removed, sizes and lines of input/included/output files, etc.).
- Simple and documented command-line interface.

## Assumptions
- Files included via `#include` are located in the current working directory.
- The input file contains only the `main` code block (no other functions).
- Local variables are declared at the beginning of `main` in contiguous lines; global variables before `main` in contiguous lines.
- Data types in declarations are correct.

## Requirements
- GCC (to compile).
- POSIX-like system or Windows with compatible tooling.
- Command-line compilation required (e.g., `gcc`).

## Project Structure
The program must be organized into at least 3 files:
- `main.c` — entry point and CLI parsing.
- `precompiler.c/h` — main functions (parsing, include, comment removal, identifier check).
- (optional) other modules for utilities, I/O, and statistics.

Dynamic memory allocation is preferred.

## CLI Options
The program accepts three main parameters:

- `-i`, `--in <file>`    (mandatory) input file containing the C code to process
- `-o`, `--out <file>`   (optional)  output file; if omitted, output is written to stdout
- `-v`, `--verbose`      (optional)  enables printing of processing statistics to stdout

Examples:
- Process and write to stdout:
    myPreCompiler input_filename.c
    or
    myPreCompiler -i input_filename.c

- Process and write to file:
    myPreCompiler -i input_filename.c -o output_filename.c

- With statistics:
    myPreCompiler -v -i input_filename.c -o output_filename.c

Optional note: statistics can be sent to stderr to allow separate redirection of the processed code.

## Output and Statistics
If `-o` is specified, the processed code is written to the indicated file; otherwise to stdout. Statistics (enabled with `-v`) include:
- number of variables checked;
- number of errors detected;
- for each error: filename and line number;
- number of comment lines removed;
- number of included files;
- for the input file: size in bytes and number of lines (pre-processing);
- for each included file: size in bytes and number of lines (pre-processing);
- number of lines and size of the output.

## Handled Errors
The program must handle and report:
- errors in CLI parameters/arguments;
- file opening error (input or included files);
- reading error (empty or corrupt file);
- file writing or closing error.

## Compilation
Minimal example:
gcc -std=c11 -Wall -Wextra -o myPreCompiler main.c precompiler.c

(Adapt to actual project files.)

## Testing and Verification
- Provide a pool of test files (included by the instructor).
- Prepare group test cases covering:
    - multiple and recursive includes;
    - multiline and inline comments;
    - contiguous global and local declarations;
    - valid and invalid variable names;
    - missing or corrupt files.
- Verify output and statistics; try stdout/stderr redirection to separate code and statistics.

## Quick Usage Examples
- Output to file and statistics to stdout:
    myPreCompiler -v -i input.c -o output.c

- Output to stdout, statistics to stderr (if implemented):
    myPreCompiler -v -i input.c 1>output.c 2>stats.txt
