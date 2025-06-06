/*
File di prova per l'homework1
COMMENTO
COMMENTO
COMMENTO// commento
COMMENTO
*/

int main()
{
    // =========================
    // 1. Variabili semplici
    // =========================
    int a;
    float x, y, z;
    char ch = 'a';
    double pi = 3.14, e = 2.718;

    // =========================
    // 2. Puntatori
    // =========================
    int *ptr;
    char *p1, *p2, *p3;
    float *pf1, *pf2;

    // =========================
    // 3. Array
    // =========================
    int arr1[10];
    float arr2[2], arr3[5], fval;
    char str1[20], str2[100];

    // =========================
    // 4. Stringhe
    // =========================
    char *nome = "Mario";
    char nome2[] = "Luigi";
    char *nomi[] = {"Alice", "Bob", "Charlie"};

    // =========================
    // 5. Combinazioni e dichiarazioni multiple
    // =========================
    int arr4[5], *pb, c = 3, *pd[2];
    char c1, *c2 = "test", c3[10];

    // =========================
    // 6. Tipi composti e modificatori
    // =========================
    unsigned int u1, u2;
    long long int big = 999;
    const int cx, cy;
    volatile float vf;
    static char sc;

    // =========================
    // 7. Inizializzazioni complesse
    // =========================
    int aa = 1, bb = 2, cc = aa + bb;
    char *s1 = "abc", *t1 = "def";
    float valori[3] = {1.0, 2.0, 3.0}, *punt;

    // =========================
    // 8. Array multidimensionali e stringhe
    // =========================
    char nome3[10] = "Mario";
    char lista[3][20] = {"A", "B", "C"};
    int mat[2][3] = {{1, 2, 3}, {4, 5, 6}};

    // =========================
    // 9. Casi limite e dichiarazioni insolite
    // =========================
    int *arr5[5], arr6[3], *pc;
    double *darr[2][2];
    char *empty = "";

    // =========================
    // 10. Stringa letterale e caratteri speciali
    // =========================
    char *s2 = "a, bc";
    char *escaped = "line1\nline2\tend";

    // =========================
    // 11. Assegnazione a funzione
    // =========================
    int intero = get_numero();

    // =========================
    // 12. Strutture, enum, typedef
    // =========================
    enum colori
    {
        ROSSO,
        VERDE,
        BLU
    };
    typedef struct
    {
        int x;
    } punto;
    struct persona
    {
        char nome[20];
        int eta;
    } p1, p2;

    // =========================
    // 13. Righe da ignorare (non variabili)
    // =========================
    void funzione();
    for (int i = 0; i < 10; i++)
    {
    }
    x = 42;

    // =========================
    // 14. Nomi invalidi
    // =========================
    int 1abc;
    char nome - utente;
    float @val;

// =========================
// 15. Dichiarazioni con macro e typedef personalizzati
// =========================
#define MYTYPE int
    MYTYPE m1, m2;
    typedef unsigned long ulong;
    typedef unsigned long long tipo_custom;
    ulong bigval = 123456789UL;
    tipo_custom customval = 987654321ULL;

    // =========================
    // 16. Variabili shadowing e scope
    // =========================
    int shadow = 1;
    {
        int shadow = 2;
        float inner = 3.14;
    }

    // =========================
    // 17. Variabili con underscore e maiuscole
    // =========================
    int _private, __hidden, VAR_UPPERCASE, var_mixed_Case;

    // =========================
    // 18. Variabili con caratteri limite
    // =========================
    int _1, a1_, _a1b2c3_;

    // =========================
    // 19. Variabili con inizializzazione tramite funzione
    // =========================
    int from_func = get_numero();

    return 0;
}