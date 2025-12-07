#include "lab.h"
int main(int argc,char* argv[]){
    char* input_file=argv[1];
    char* encode_file=argv[2];
    char* decode_file=argv[3];
    int freq[256];
    count_freq(input_file,freq);
    Node* tree=new_tree(freq);
    char codes[256][256]={0};
    char code[256];
    generateCodes(tree,code,0,codes);
    fcode(input_file,encode_file,codes);
    decode(encode_file,decode_file,tree);
    return 0;
}