#include <string.h>
#include "lab.h"
void generateCodes(Node* root,char* code,int len,char(*codes)[256]){
    // если дошли до одного из концов дерева то сохраняем код
    if (root->left==NULL && root->right==NULL){
        code[len]='\0';
        strcpy(codes[root->symv],code);
        return;
    }
    //влево приписываем нули
    code[len]='0';
    generateCodes(root->left,code,len+1,codes);
    //вправо приписываем единицы
    code[len]='1';
    generateCodes(root->right,code,len+1,codes);
}