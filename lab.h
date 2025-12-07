#ifndef LAB_H
#define LAB_H
#include <stdio.h>
typedef struct Node {
    unsigned char symv;
    int freq;
    struct Node *left, *right;
} Node;
// tree.c
Node* new_node(unsigned char symv, int freq);
Node* new_tree(int* freq);
// frequency.c
void count_freq(char* ffile, int* freq);
// codes.c
void generateCodes(Node* root, char* code, int len, char (*codes)[256]);
// encode.c
void fcode(char* inputFile, char* outputFile, char (*codes)[256]);
// decode.c
void decode(const char* inputFile, const char* outputFile, Node* tree);
#endif