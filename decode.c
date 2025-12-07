#include "lab.h"
void decode(const char* inputFile,const char* outputFile,Node* tree){
    FILE* input=fopen(inputFile,"rb");
    FILE* output=fopen(outputFile,"wb");
    unsigned char current_byte;
    int bit;
    Node* current=tree;
    // читаем первый байт
    int last_bits=fgetc(input);
    if (last_bits==0) last_bits=8;
    fseek(input,1,SEEK_SET);
    fseek(input,0,SEEK_END);
    long file_size=ftell(input);
    fseek(input,1,SEEK_SET);
    long bytes_to_read = file_size - 2;
    long i;
    for (i=0;i<bytes_to_read;i++){
        current_byte=fgetc(input);
        for (int j=7;j>=0;j--){
            bit=(current_byte >> j) & 1;
            current=(bit==0) ? current->left : current->right;
            if (current->left==NULL && current->right==NULL){
                fputc(current->symv, output);
                current=tree;
            }
        }
    }
    current_byte=fgetc(input);
    for (int j=7; j>=8-last_bits; j--){
        bit = (current_byte >> j) & 1;
        current = (bit==0) ? current->left : current->right;
        if (current->left==NULL && current->right==NULL){
            fputc(current->symv, output);
            current=tree;
        }
    }
    fclose(input);
    fclose(output);
}