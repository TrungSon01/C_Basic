#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;
int exists(Node *head, int x){
    while (head != NULL){
        if (head->data == x) return 1;
        head = head->next;
    }
    return 0;
}Node * make_node(int data){
    Node * new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
    printf("Memory allocation failed\n");
    exit(1);
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

Node * add_last(Node *head, int data){
    Node * new_node = make_node(data);
    if (head == NULL) {
        return new_node;
    }
    Node * current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

Node * add_first(Node *head, int data){
    Node * new_node = make_node(data);
    new_node->next = head;
    return new_node;
}

Node * remove_data(Node *head, int data){
    while (head != NULL && head->data == data){
        Node *tmp = head;
        head = head->next;
        free(tmp);
    }

    Node *current = head;
    while (current != NULL && current->next != NULL){
        if (current->next->data == data){
            Node *tmp = current->next;
            current->next = current->next->next;
            free(tmp);
        } else {
            current = current->next;
        }
    }
    return head;
}
Node * add_after_data(Node * head, int u, int v){
    if (!exists(head, v) || exists(head, u)) return head;

    Node *current = head;
    while (current != NULL){
        if (current->data == v){
            Node *new_node = make_node(u);
            new_node->next = current->next;
            current->next = new_node;
            return head;
        }
        current = current->next;
    }
    return head;
}
Node * add_before_data(Node * head, int u, int v){
    if (!exists(head, v) || exists(head, u)) return head;

    if (head->data == v){
        Node *new_node = make_node(u);
        new_node->next = head;
        return new_node;
    }

    Node *current = head;
    while (current->next != NULL){
        if (current->next->data == v){
            Node *new_node = make_node(u);
            new_node->next = current->next;
            current->next = new_node;
            return head;
        }
        current = current->next;
    }
    return head;
}
Node * reverse (Node * head){
    if (  head == NULL || head->next == NULL) {
        return head;
    }
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;   // lưu node tiếp theo
        current->next = prev;   // đảo chiều
        prev = current;         // tiến prev
        current = next;         // tiến current
    }

    return prev; // head mới
}
int main() {
    int n, x;
    Node *head = NULL;

    // nhập số lượng phần tử
    scanf("%d", &n);

    // nhập danh sách ban đầu
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        head = add_last(head, x);
    }

    char command[20];

    while (1) {
        scanf("%s", command);

        if (strcmp(command, "#") == 0) {
            break;
        }

      if (strcmp(command, "addlast") == 0) {
    int val;
    scanf("%d", &val);
    if (!exists(head, val))
        head = add_last(head, val);
}

        else if (strcmp(command, "addfirst") == 0) {
            int val;
            scanf("%d", &val);
            head = add_first(head, val);
        }

        else if (strcmp(command, "addafter") == 0) {
            int u, v;
            scanf("%d %d", &u, &v);
            head = add_after_data(head, u, v);
        }

        else if (strcmp(command, "addbefore") == 0) {
            int u, v;
            scanf("%d %d", &u, &v);
            head = add_before_data(head, u, v);
        }

        else if (strcmp(command, "remove") == 0) {
            int val;
            scanf("%d", &val);
            head = remove_data(head, val);
        }

        else if (strcmp(command, "reverse") == 0) {
            head = reverse(head);
        }
    }

    // in kết quả
    Node *current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    return 0;
}