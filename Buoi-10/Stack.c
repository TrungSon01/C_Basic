#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cấu trúc node
typedef struct Node {
    char name[100];
    int age;
    struct Node* next;
} Node;

// Cấu trúc stack
typedef struct Stack {
    Node* top;
} Stack;

// Hàm tạo node mới
Node* createNode(char name[], int age) {

    Node* newNode = (Node*)malloc(sizeof(Node));

    strcpy(newNode->name, name);

    newNode->age = age;

    newNode->next = NULL;

    return newNode;
}

// Hàm khởi tạo stack
Stack createStack() {

    Stack s;

    s.top = NULL;

    return s;
}

// Hàm push
Stack push(Stack s, char name[], int age) {

    Node* newNode = createNode(name, age);

    newNode->next = s.top;

    s.top = newNode;

    return s;
}

// Hàm pop
Stack pop(Stack s) {

    // Stack rỗng
    if (s.top == NULL) {

        printf("Stack rong\n");

        return s;
    }

    Node* temp = s.top;

    s.top = s.top->next;

    free(temp);

    return s;
}

// Hàm xem phần tử đầu stack
void peek(Stack s) {

    if (s.top == NULL) {

        printf("Stack rong\n");

        return;
    }

    printf("Top: %s - %d\n", s.top->name, s.top->age);
}

// Hàm in stack
void printStack(Stack s) {

    Node* temp = s.top;

    if (temp == NULL) {

        printf("Stack rong\n");

        return;
    }

    printf("\n===== STACK =====\n");

    while (temp != NULL) {

        printf("Ten: %s | Tuoi: %d\n", temp->name, temp->age);

        temp = temp->next;
    }
}

// Hàm giải phóng bộ nhớ
void freeStack(Stack s) {

    Node* temp;

    while (s.top != NULL) {

        temp = s.top;

        s.top = s.top->next;

        free(temp);
    }
}

// Hàm main
int main() {

    Stack s = createStack();

    char command[100];

    printf("Nhap lenh (# de thoat)\n");

    while (1) {

        printf(">> ");

        scanf("%s", command);

        // Thoát
        if (strcmp(command, "#") == 0) {
            break;
        }

        // push name age
        if (strcmp(command, "push") == 0) {

            char name[100];
            int age;

            scanf("%s %d", name, &age);

            s = push(s, name, age);
        }

        // pop
        else if (strcmp(command, "pop") == 0) {

            s = pop(s);
        }

        // peek
        else if (strcmp(command, "peek") == 0) {

            peek(s);
        }

        // print
        else if (strcmp(command, "print") == 0) {

            printStack(s);
        }

        // Sai lệnh
        else {

            printf("Lenh khong hop le\n");
        }
    }

    freeStack(s);

    return 0;
}