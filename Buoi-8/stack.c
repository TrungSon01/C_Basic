#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include<stdlib.h>
#define MAX 500
typedef struct Stack {
    int arr[MAX];
    int top;
}stack;

stack * init(){
    stack * tmp = (stack*)malloc(sizeof(stack));
    tmp->top=-1;
    return tmp;
    
}

int isEmpty(stack*s){
    if (s->top ==-1) return 1;
    return 0;
}
int isFull(stack*s){
    if(s->top >= MAX-1) return 1;
    return 0;
}

void push (stack *s, int value){
     if (isFull(s)){
        printf("%s","ERR");
        exit(1);
     }
     s->arr[++(s->top)] = value;
}
int pop (stack *s) {
    if (isEmpty(s)){
    printf("%s","ERR");
    exit(1);
    }
    return s->arr[(s->top)--];
}


int main() {
    stack *s = init();
    push(s,5);
    push(s,6);
    push(s,7);
    printf ("%d\n",pop(s));
    printf ("%d\n",pop(s));
    printf ("%d\n",pop(s));

    free(s);
    return 0;
}