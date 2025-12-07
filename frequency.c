#include <stdio.h>
#include "lab.h"
void count_freq(char* ffile,int* freq){
    FILE* file=fopen(ffile,"rb");
    for (int i=0;i<256;i++) {
        freq[i]=0;
    }
    int c;
    while ((c=fgetc(file))!=EOF){
        freq[c]++;
    }
    fclose(file);
}