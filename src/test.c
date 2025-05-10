#include <stdio.h>

int main(int argv, char *args[])
{
    for (int i = 0; i < argv; i++)
        printf("%s", args[i]);
    return 0;
}