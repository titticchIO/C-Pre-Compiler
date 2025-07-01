// Test header

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned int uint;

typedef struct
{
    char *name;  // Name of the person
    int age;     // Age of the person
    char *email; // Email address of the person
} Persona;

struct Citta
{
    char *nome;    // Name of the city
    char *nazione; // Country of the city
};

extern int counter;  // Global counter variable
extern char *string; // Global string variable