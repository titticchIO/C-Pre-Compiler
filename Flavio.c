#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


bool detCommentsAllLine(char stringa[]) {
    if (stringa[0] == stringa[1] == '/') return true;
}

typedef struct {
    int start;
    int end;
} CommentInLine;

CommentInLine* detCommentsInLine(char stringa[], int* count){
    int size = 0;
    int arraySize = 3;
    int succ = -1;
    CommentInLine* comments = malloc(arraySize * sizeof(CommentInLine));
    for (int i = 0; i < strlen(stringa); i++) {
        if (stringa[i] == '*' && stringa[i+1] == '/' && i > succ){
            if (size >= arraySize){
                arraySize *= 2;
                comments = realloc(comments, arraySize * sizeof(CommentInLine));
            }
            comments[size].start = succ-1;
            comments[size].end = i+1;
            size++;
        }

        if (stringa[i] == '/'){
            if (stringa[i+1] == '/'){
                if (size >= arraySize){
                    arraySize *= 2;
                    comments = realloc(comments, arraySize * sizeof(CommentInLine));
                }
                comments[size].start = i;
                comments[size].end = strlen(stringa) - 1;
                size++;
                break;
            }
            if (stringa[i+1] == '*') {
                succ = i + 1;
            }
        };
    }
    *count = size;  // Restituisce il numero totale di commenti trovati
    return comments;
}



int main(){
    char stringa[] = "ciao/*bubu*/siuuum/*gg";
    int count;
    CommentInLine* comments = detCommentsInLine(stringa, &count);
    // Stampa gli intervalli dei commenti
    for (int i = 0; i < count; i++) {
        printf("Comment %d: Start = %d, End = %d\n", i + 1, comments[i].start, comments[i].end);
    }
}


int detCommentsMultiLine(char stringa[]) {}


