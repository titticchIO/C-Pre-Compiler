// clang-format off
// Test esecuzione homework1

#include "include1.c"
int main(int argc, char **argv)
{
    // Variabili valide
    int a;
    int x=0,y=0;
    char b,c,    d = 'd';
    int n = 42; bool flag = true; char *str = "Hello, World!";
    int *ptr = &n;
    int arr[] = {1, 2, 3, 4, n};
    int ages[5] = {25, 30, 35, 40, 45};
    long long ll = 1234567890123456789LL;
    Persona p1 = {"Alice", ages[1], "alice@mail.com"};
    struct Citta c1 = {"Roma", "Italia"};
    
    // Variabili non valide
    /*int 8invalid = 10;
    char *invalid@name = "Invalid";
    bool invalid flag= false;*/
    
    // Stampare il numero di argomenti
    printf("Number of arguments: %d\n", argc);
    // Stampare gli argomenti
    for (a = 0; a < argc; a++)
    {
        printf("Argument %d: %s\n", a, argv[a]);
    }

    /* Stampa una piramide di asterischi
    *
    **
    ***
    ****
    */
    while (y < 5){
        while(x < y){
            printf("*");
            x++;
        }  
        printf("\n");
        y += 1;
        x = 0;
    }
    // Stampa la sequenza di Fibonacci
    printf("Fibonacci sequence:\n");
    for (int i = 0; i < 20; i++)
        printf("%d ", get_fibonacci(i));
    printf("\n");
    
    // Lancia un dado 6 volte
    printf("\nRolling a die 6 times:\n");
    for (int i = 0; i < 6; i++)
    print_random_num(6); 
    /*
    Commento multilinea
    
    
    
    
    */
    
    
    return 0;
}
// clang-format on