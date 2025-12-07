#include <stdlib.h>
#include "lab.h"
Node* new_node(unsigned char symv,int freq){
    Node* node=(Node*)malloc(sizeof(Node));
    node->symv=symv;
    node->freq=freq;
    node->left=node->right=NULL;
    return node;
}
Node* new_tree(int* freq){
    //массив для узлов
    Node* nodes[256];
    //счетчик узлов
    int count=0;
    // создаем концы дерева для каждого символа из файла
    for (int i=0;i<256;i++){
        if (freq[i]>0){
            nodes[count++]=new_node(i,freq[i]);
        }
    }
    //ищем минимумы и объединяем их в один узел
    while (count>1){
        //предполагаем что первые два элемента минимумы
        int min1=0,min2=1;
        if (nodes[min1]->freq > nodes[min2]->freq){
            int temp=min1;
            min1=min2;
            min2=temp;
        }
        //проверяем есть ли меньше в остальном массиве
        for (int i=2;i<count;i++){
            if (nodes[i]->freq < nodes[min1]->freq){
                min2=min1;
                min1=i;
            } 
            else if (nodes[i]->freq < nodes[min2]->freq){
                min2=i;
            }
        }
        //создаем узел из двум минимуальных элементов, его freq равна сумме левого и правого
        Node* up_node=new_node(0,nodes[min1]->freq + nodes[min2]->freq);
        up_node->left=nodes[min1];
        up_node->right=nodes[min2];
        // в меньший из минимумов записываем получившийся узел
        nodes[min1]=up_node;
        // в другой минимум записываем последний и сокращаем весь массив
        nodes[min2]=nodes[count-1];
        count--;
        //делаем до тех пор пока не создадим так все дерево
    }
    //функция возвращает указатель на вершину дерева
    return nodes[0];
}