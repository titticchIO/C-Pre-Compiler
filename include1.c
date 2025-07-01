// Funzioni di test per il progetto homework1
#include "include2.h"

int get_fibonacci(int n)
{
    if (n <= 1)
        return n;
    return get_fibonacci(n - 1) + get_fibonacci(n - 2);
}

void print_random_num(int max)
{
    int random_num = rand() % max + 1; // Genera un numero casuale tra 1 e max
    printf("%d\n", random_num);
}