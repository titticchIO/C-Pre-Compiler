// clang-format off
// Test esecuzione homework1

#include "include1.c"
int main(int argc, char *argv[])
{
    // Variabili valide
    uint a;  //manca
    int x=0,y=0;
    char b,c,    d = 'd';
    double n = 42.0; bool flag = true; char *str = "Hello, World!";
    char *virgola = strchr(str, ',');
    int *ptr = &n;
    int arr[] = {1, 2, 3, 4, n};
    char **arr2={"Hello","World", "!"};
    int ages[5] = {25, 30, 35, 40, 45};
    long long ll = 123456789123456789LL;
    Persona p1 = {"Alice", ages[1], "alice@mail.com"};  //manca
    struct Citta c1 = {"Roma", "Italia"};    //manca
    static const float PI = 3.14; char another_string[] = "Domodossola";

    // Variabili non valide
    Persona 8invalid = 10,*invalid@name;
    bool invalid flag= false;
    int while;
    uint a_very_long_variable_name_that_is_definitely_over_31_chars;
    int for = 0;
    // Riga mista
    float invalid-float; Persona i = 0;

    // Stampare il numero di argomenti
    printf("Number of arguments: %d\n", argc);
    // Stampare gli argomenti
    for (a = 0; a < argc; a++)
    {
        printf("Argument %d: %s\n", a, argv[a]);
    }

    n=a*0.17;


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
            counter=x;
        }  
        printf("\n");
        y += 1;
        x = 0;
    }
    // Stampa la sequenza di Fibonacci
    printf("Fibonacci sequence:\n");
    for (int i = 0; i < 20; i++)
        printf("%d ", fibonacci(i));
    printf("\n");
    
    
    // Lancia un dado 6 volte
    printf("\nRolling a die 6 times:\n");
    for (int i = 0; i < 6; i++)
    print_random_num(6); 
    /*
    Commento multilinea
    
    int inval1d=3;
    
    
    */
   
    
   
    return 0;
}
// clang-format on