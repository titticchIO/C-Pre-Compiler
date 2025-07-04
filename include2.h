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

#define 1NUM 42
#define e 2.71828182845904523536
#define GRAVITY 9.81

extern int counter;  // Global counter variable
extern char *string; // Global string variable