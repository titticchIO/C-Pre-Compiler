#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

/*
1. Il primo carattere in un identificatore deve essere una lettera o
   underscore ( _ ) e può essere seguito solo da qualsiasi lettera, numero o
   underscore
2. Non devono iniziare con una cifra
3. Le lettere maiuscole e minuscole sono distinte. Cioè, gli identificatori
   fanno distinzione tra maiuscole e minuscole
4. Le virgole o gli spazi vuoti non sono consentiti all'interno di un
   identificatore
5. Le parole chiave non possono essere utilizzate come identificatore
6. Gli identificatori non devono avere una lunghezza superiore a 31
   caratteri
*/

// clang-format off
char *keywords[] = {"auto", "else", "long", "switch", "break", "enum", "register", "typedef", "case", "extern", "return",
"union", "char", "float", "short", "unsigned", "const", "for", "signed", "void", "continue", "goto", "sizeof", "volatile",
"default", "if", "static", "while", "do", "int", "struct", "_Packed", "double"};
// clang-format on
int keywords_len = sizeof(keywords) / sizeof(keywords[0]);

bool is_keyword(char variabile[])
{
    for (int i = 0; i < keywords_len; i++)
        if (strcmp(keywords[i], variabile) == 0)
            return true;
    return false;
}

int is_valid(char variabile[])
{
    if (isdigit(variabile[0]) || is_keyword(variabile))
    {
        return 0;
    }

    for (int i = 0; i < strlen(variabile); i++)
        if (!(isalnum(variabile[i]) || variabile[i] == '_'))
            return 0;

    return 1;
}

int main()
{
    char variabile[] = "int";
    printf("%d", is_valid(variabile));
}