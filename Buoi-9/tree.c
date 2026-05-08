#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>

typedef struct BTree{
    int data;
    struct Btree* right;
    struct Btree* left;

}Btree;

Btree* make_root(int data){
    Btree *tmp = (Btree*) malloc(sizeof(Btree));
    tmp->data = data;
    tmp->left =NULL;
    tmp->right =NULL;
    return tmp;
}

Btree* insert()

int main() {



    return 0;
}