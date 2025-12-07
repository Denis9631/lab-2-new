#include "lab.h"
void fcode(char* inputFile,char* outputFile,char(*codes)[256]){
    FILE* input=fopen(inputFile,"rb");
    FILE* output=fopen(outputFile,"wb");
    unsigned char buffer=0;
    int count=0;
    int c;
    fputc(0,output);
    while ((c=fgetc(input))!=EOF){
        char* code=codes[c];
        for (int i=0; code[i]; i++){
            buffer=(buffer<<1)|(code[i]-'0');
            count++;
            if (count==8){
                fputc(buffer,output);
                buffer=0;
                count=0;
            }
        }
    }
    unsigned char last=(count==0) ? 8 : count;
    if (count>0) buffer<<=(8-count);
    fseek(output,0,SEEK_SET);
    fputc(last,output);
    fseek(output, 0, SEEK_END);
    if (count>0) fputc(buffer, output);
    fclose(input);
    fclose(output);
}