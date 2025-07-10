
//------------------------------------------------------CREAZIONE DI TIPI CUSTOM-------------------------------------------------------------
char *Qui Inizia testTipi;

typedef union {
    //struttura vuota...
} TipoUnion, int;                                       //int è una parola riservata non puo essere usata come nome di variabile

typedef struct {
    TipoMessaggio tipo;                                 //variabili dichiarate con un tipo custom vengono comunque individuate 
    TipoUnion contenuto;                                //variabili dichiarate con un tipo custom vengono comunque individuate
} Messaggio;                                            //tipi custom

typedef enum {
    TIPO1,                                             
    TIPO2,                                             
    TIPO3                                              
} TipoMessaggio;                                        //tipo custom

typedef float Anno;                                     //tipo custom
typedef int Quantita, ciao1;                            //tipo custom

//------------------------------------------------------UNION, ENUM E STRUCT-------------------------------------------------------------
union {                                                    
    int nome1;                                          //nome di variabile
};

enum Colore {                                           //alias                                           
    ROSSO,   
    VERDE,   
    BLU      
} c, 8z;                                                //2 nomi di variabili

struct Impiegato 
{   int questaPotrebbeSparirePerColpaDellaGraffa;       //nome di variabile  
    int matricola;                                      //nome di variabile   
    char *nome;                                         //nome di variabile
} strutturaInizializzataSubito,                         //nome di variabile
  7messaggi, nome con spazi;                            //2 nomi NON validi

#include "testCommenti.c"