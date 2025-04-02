#include <stdio.h>
#include <string.h>

int main()
{
    // Commento 1
    int var1;

    int *var2;

    char var3;
    // Commento 2
    char *var4;
    float var5;
    int i;
    // Commento 3
    var1 = 10;

    // Commento 4
    var2 = &var1;
    var3 = 'c';
    /* var4= */
    var5 = 1.1;

    // Commento 5

    for (i = 0; i < var1; i++)
    {
        var5++;
    }

    printf("output stampato: indirizzo var1: %p", var2);
    return 0;
}