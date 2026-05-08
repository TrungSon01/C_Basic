#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cấu trúc node
typedef struct Node {
    char name[100];
    int age;
    struct Node* next;
} Node;

// Hàm tạo node mới
Node* createNode(char name[], int age) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    strcpy(newNode->name, name);
    newNode->age = age;
    newNode->next = NULL;

    return newNode;
}

// Hàm thêm đầu danh sách
Node* insertHead(Node* head, char name[], int age) {

    Node* newNode = createNode(name, age);

    newNode->next = head;

    return newNode;
}

// Hàm thêm cuối danh sách
Node* insertLast(Node* head, char name[], int age) {

    Node* newNode = createNode(name, age);

    // Nếu danh sách rỗng
    if (head == NULL) {
        return newNode;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;

    return head;
}

// Hàm chèn sau một user
Node* insertAfter(Node* head, char target[], char name[], int age) {

    Node* temp = head;

    // Tìm user target
    while (temp != NULL && strcmp(temp->name, target) != 0) {
        temp = temp->next;
    }

    // Không tìm thấy
    if (temp == NULL) {
        printf("Khong tim thay %s\n", target);
        return head;
    }

    Node* newNode = createNode(name, age);

    newNode->next = temp->next;
    temp->next = newNode;

    return head;
}

// Hàm xóa user
Node* removeNode(Node* head, char name[]) {

    Node* temp = head;
    Node* prev = NULL;

    // Nếu node đầu cần xóa
    if (temp != NULL && strcmp(temp->name, name) == 0) {

        head = temp->next;

        free(temp);

        return head;
    }

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // Không tìm thấy
    if (temp == NULL) {
        printf("Khong tim thay %s\n", name);
        return head;
    }

    prev->next = temp->next;

    free(temp);

    return head;
}

// Hàm đảo danh sách
Node* reverseList(Node* head) {

    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;

    while (current != NULL) {

        next = current->next;

        current->next = prev;

        prev = current;
        current = next;
    }

    return prev;
}

// Hàm in danh sách
void printList(Node* head) {

    Node* temp = head;

    if (temp == NULL) {
        printf("Danh sach rong\n");
        return;
    }

    printf("\n===== DANH SACH =====\n");

    while (temp != NULL) {
        printf("Ten: %s | Tuoi: %d\n", temp->name, temp->age);
        temp = temp->next;
    }
}

// Hàm giải phóng bộ nhớ
void freeList(Node* head) {

    Node* temp;

    while (head != NULL) {

        temp = head;

        head = head->next;

        free(temp);
    }
}

// Hàm main
int main() {

    Node* head = NULL;

    char command[100];

    printf("Nhap lenh (# de thoat)\n");

    while (1) {

        printf(">> ");

        scanf("%s", command);

        // Thoát
        if (strcmp(command, "#") == 0) {
            break;
        }

        // inserthead name age
        if (strcmp(command, "inserthead") == 0) {

            char name[100];
            int age;

            scanf("%s %d", name, &age);

            head = insertHead(head, name, age);
        }

        // insertlast name age
        else if (strcmp(command, "insertlast") == 0) {

            char name[100];
            int age;

            scanf("%s %d", name, &age);

            head = insertLast(head, name, age);
        }

        // insertafter target newname age
        else if (strcmp(command, "insertafter") == 0) {

            char target[100];
            char name[100];
            int age;

            scanf("%s %s %d", target, name, &age);

            head = insertAfter(head, target, name, age);
        }

        // remove name
        else if (strcmp(command, "remove") == 0) {

            char name[100];

            scanf("%s", name);

            head = removeNode(head, name);
        }

        // reverse
        else if (strcmp(command, "reverse") == 0) {

            head = reverseList(head);
        }

        // print
        else if (strcmp(command, "print") == 0) {

            printList(head);
        }

        // Sai lệnh
        else {
            printf("Lenh khong hop le\n");
        }
    }

    freeList(head);

    return 0;
}