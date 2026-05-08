#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cấu trúc customer
typedef struct Customer {

    char id[8];
    char name[21];
    char level[7];

    struct Customer* next;

} Customer;

// Hàm tạo node mới
Customer* createNode(char id[], char name[], char level[]) {

    Customer* newNode = (Customer*)malloc(sizeof(Customer));

    strcpy(newNode->id, id);
    strcpy(newNode->name, name);
    strcpy(newNode->level, level);

    newNode->next = NULL;

    return newNode;
}

// Hàm create danh sách rỗng
Customer* createList() {

    return NULL;
}

// Hàm insert cuối
Customer* insertLast(Customer* head, char id[], char name[], char level[]) {

    Customer* newNode = createNode(id, name, level);

    // Nếu danh sách rỗng
    if (head == NULL) {
        return newNode;
    }

    Customer* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;

    return head;
}

// Hàm print danh sách
void printList(Customer* head) {

    // Nếu danh sách rỗng
    if (head == NULL) {

        printf("EMPTY\n");

        return;
    }

    Customer* temp = head;

    while (temp != NULL) {

        printf("%s %s %s\n",
               temp->id,
               temp->name,
               temp->level);

        temp = temp->next;
    }
}

// Hàm xóa toàn bộ VIP
Customer* removeVIP(Customer* head) {

    // Xóa VIP ở đầu danh sách
    while (head != NULL &&
           strcmp(head->level, "VIP") == 0) {

        Customer* temp = head;

        head = head->next;

        free(temp);
    }

    Customer* current = head;

    while (current != NULL &&
           current->next != NULL) {

        // Nếu node tiếp theo là VIP
        if (strcmp(current->next->level, "VIP") == 0) {

            Customer* temp = current->next;

            current->next = temp->next;

            free(temp);
        }

        else {
            current = current->next;
        }
    }

    return head;
}

// Hàm đếm GOLD
void countGold(Customer* head) {

    int count = 0;

    Customer* temp = head;

    while (temp != NULL) {

        if (strcmp(temp->level, "GOLD") == 0) {
            count++;
        }

        temp = temp->next;
    }

    if (count == 0) {
        printf("NO GOLD\n");
    }

    else {
        printf("%d\n", count);
    }
}

// Hàm giải phóng bộ nhớ
void freeList(Customer* head) {

    Customer* temp;

    while (head != NULL) {

        temp = head;

        head = head->next;

        free(temp);
    }
}

// Hàm main
int main() {

    Customer* head = NULL;

    char command[100];

    while (1) {

        scanf("%s", command);

        // Create
        if (strcmp(command, "Create") == 0) {

            head = createList();
        }

        // Insert x y z
        else if (strcmp(command, "Insert") == 0) {

            char id[8];
            char name[21];
            char level[7];

            scanf("%s %s %s",
                  id,
                  name,
                  level);

            head = insertLast(head,
                              id,
                              name,
                              level);
        }

        // Print
        else if (strcmp(command, "Print") == 0) {

            printList(head);
        }

        // Vip
        else if (strcmp(command, "Vip") == 0) {

            head = removeVIP(head);
        }

        // Gold
        else if (strcmp(command, "Gold") == 0) {

            countGold(head);
        }

        // Kết thúc
        else if (strcmp(command, "#") == 0) {
            break;
        }
    }

    freeList(head);

    return 0;
}