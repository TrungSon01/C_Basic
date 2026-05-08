#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cấu trúc node
typedef struct Node {
    char name[100];
    int age;
    struct Node* next;
} Node;

// Cấu trúc queue
typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

// Hàm tạo node mới
Node* createNode(char name[], int age) {

    Node* newNode = (Node*)malloc(sizeof(Node));

    strcpy(newNode->name, name);

    newNode->age = age;

    newNode->next = NULL;

    return newNode;
}

// Hàm khởi tạo queue
Queue createQueue() {

    Queue q;

    q.front = NULL;
    q.rear = NULL;

    return q;
}

// Hàm thêm phần tử vào queue
Queue enqueue(Queue q, char name[], int age) {

    Node* newNode = createNode(name, age);

    // Nếu queue rỗng
    if (q.front == NULL) {

        q.front = newNode;
        q.rear = newNode;

        return q;
    }

    q.rear->next = newNode;

    q.rear = newNode;

    return q;
}

// Hàm xóa phần tử đầu queue
Queue dequeue(Queue q) {

    // Queue rỗng
    if (q.front == NULL) {

        printf("Queue rong\n");

        return q;
    }

    Node* temp = q.front;

    q.front = q.front->next;

    // Nếu queue rỗng sau khi xóa
    if (q.front == NULL) {
        q.rear = NULL;
    }

    free(temp);

    return q;
}

// Hàm xem phần tử đầu queue
void peek(Queue q) {

    if (q.front == NULL) {

        printf("Queue rong\n");

        return;
    }

    printf("Front: %s - %d\n", q.front->name, q.front->age);
}

// Hàm in queue
void printQueue(Queue q) {

    Node* temp = q.front;

    if (temp == NULL) {

        printf("Queue rong\n");

        return;
    }

    printf("\n===== QUEUE =====\n");

    while (temp != NULL) {

        printf("Ten: %s | Tuoi: %d\n", temp->name, temp->age);

        temp = temp->next;
    }
}

// Hàm giải phóng bộ nhớ
void freeQueue(Queue q) {

    Node* temp;

    while (q.front != NULL) {

        temp = q.front;

        q.front = q.front->next;

        free(temp);
    }
}

// Hàm main
int main() {

    Queue q = createQueue();

    char command[100];

    printf("Nhap lenh (# de thoat)\n");

    while (1) {

        printf(">> ");

        scanf("%s", command);

        // Thoát
        if (strcmp(command, "#") == 0) {
            break;
        }

        // enqueue name age
        if (strcmp(command, "enqueue") == 0) {

            char name[100];
            int age;

            scanf("%s %d", name, &age);

            q = enqueue(q, name, age);
        }

        // dequeue
        else if (strcmp(command, "dequeue") == 0) {

            q = dequeue(q);
        }

        // peek
        else if (strcmp(command, "peek") == 0) {

            peek(q);
        }

        // print
        else if (strcmp(command, "print") == 0) {

            printQueue(q);
        }

        // Sai lệnh
        else {

            printf("Lenh khong hop le\n");
        }
    }

    freeQueue(q);

    return 0;
}