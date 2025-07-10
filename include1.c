// Funzioni di test per il progetto homework1
#include "include2.h"
#include "test_final.c" // Inclusione reciproca
int fibonacci(int n)
{
    if (n <= 1)
        return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void print_random_num(int max)
{
    int random_num = rand() % max + 1; // Genera un numero casuale tra 1 e max
    printf("%d\n", random_num);
}