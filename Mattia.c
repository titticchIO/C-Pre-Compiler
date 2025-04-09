#include <stdio.h>
#include <stdbool.h>
#include <string.h>
/*- un identificatore non può essere una parola riservata (if,return,do,for,while,int,double...);
  - il primo carattere di un identificatore deve essere una lettera o '_' e può essere seguito solo da qualsiasi lettera, numero o underscore;
  - non devono iniziare con una cifra;
  - attenzione al case-sensitive;
  - virgole e spazi non sono consentiti all'interno di un identificatore;
  - lunghezza massima di un identificatore è 31 caratteri;
  - vengono inserite all'inizio del programma per i test;
  - più variabili possono essere dichiarate sulla stessa riga;
  - più variabili dichiarate su una stessa riga dello stesso tipo (int a,b,c;)*/
int main() {
    // bool flag = true;
    char cium[] = "ciao";
    printf("%s\n",cium);
}
