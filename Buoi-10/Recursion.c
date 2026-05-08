// số nguyên sang số nhị phân:
#include <stdio.h>

void toBinary(int n) {
    if (n == 0) return;

    toBinary(n / 2);
    printf("%d", n % 2);
}

int main() {
    int n;
    scanf("%d", &n);

    if (n == 0) {
        printf("0");
        return 0;
    }

    toBinary(n);
    return 0;
}

// liệt kê xâu nhị phân:
#include <stdio.h>

int n;
int a[20];

void Try(int i){
    for (int j = 0; j <= 1; j++){
        a[i] = j;

        if (i == n){
            for (int k = 1; k <= n; k++){
                printf("%d", a[k]);
            }
            printf("\n");
        } else {
            Try(i + 1);
        }
    }
}

int main(){
    scanf("%d", &n);
    Try(1);
    return 0;
}
//merge 2 link list
#include <stdio.h>
#include <stdlib.h>

// Cấu trúc node
typedef struct Node {

    int data;
    struct Node* next;

} Node;

// Hàm tạo node mới
Node* createNode(int value) {

    Node* newNode = (Node*)malloc(sizeof(Node));

    newNode->data = value;
    newNode->next = NULL;

    return newNode;
}

// Hàm insert cuối
Node* insertLast(Node* head, int value) {

    Node* newNode = createNode(value);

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

// Hàm in danh sách
void printList(Node* head) {

    Node* temp = head;

    while (temp != NULL) {

        printf("%d ", temp->data);

        temp = temp->next;
    }

    printf("\n");
}

// Hàm merge 2 list đã sort
Node* mergeSortedList(Node* head1, Node* head2) {

    Node dummy;

    Node* tail = &dummy;

    dummy.next = NULL;

    // So sánh từng node
    while (head1 != NULL && head2 != NULL) {

        if (head1->data < head2->data) {

            tail->next = head1;

            head1 = head1->next;
        }

        else {

            tail->next = head2;

            head2 = head2->next;
        }

        tail = tail->next;
    }

    // Nếu list 1 còn
    if (head1 != NULL) {
        tail->next = head1;
    }

    // Nếu list 2 còn
    else {
        tail->next = head2;
    }

    return dummy.next;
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

    Node* list1 = NULL;
    Node* list2 = NULL;

    // List 1
    list1 = insertLast(list1, 1);
    list1 = insertLast(list1, 4);
    list1 = insertLast(list1, 6);

    // List 2
    list2 = insertLast(list2, 2);
    list2 = insertLast(list2, 5);
    list2 = insertLast(list2, 10);

    printf("List 1: ");
    printList(list1);

    printf("List 2: ");
    printList(list2);

    // Merge
    Node* merged = mergeSortedList(list1, list2);

    printf("Merged List: ");
    printList(merged);

    freeList(merged);

    return 0;
}

//bài t oán đóng ngoặc:
#include <stdio.h>
#include <string.h>

#define MAX 1000005

char stack[MAX];
int top = -1;

int isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int main() {
    char s[MAX];
    scanf("%s", s);

    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];

        // nếu là mở
        if (c == '(' || c == '[' || c == '{') {
            stack[++top] = c;
        }
        // nếu là đóng
        else {
            if (top == -1) {
                printf("0");
                return 0;
            }

            if (!isMatching(stack[top], c)) {
                printf("0");
                return 0;
            }

            top--;
        }
    }

    // kiểm tra còn dư không
    if (top == -1) printf("1");
    else printf("0");

    return 0;
}
// bào taosn 2 stack
#include <stdio.h>
#include <string.h>

#define MAX 1000005

int A[MAX], B[MAX];
int topA = -1, topB = -1;

int main() {
    char cmd[10], stackName;
    int v;

    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "PUSH") == 0) {
            scanf(" %c %d", &stackName, &v);
            if (stackName == 'A') {
                A[++topA] = v;
            } else {
                B[++topB] = v;
            }
        } else if (strcmp(cmd, "POP") == 0) {
            scanf(" %c", &stackName);
            if (stackName == 'A') {
                if (topA == -1) printf("NULL\n");
                else printf("%d\n", A[topA--]);
            } else {
                if (topB == -1) printf("NULL\n");
                else printf("%d\n", B[topB--]);
            }
        }
    }

    return 0;
}
// Stack html
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000

typedef struct {
    char data[MAX][50]; // lưu từng tag
    int top;
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, char *tag) {
    strcpy(s->data[++(s->top)], tag);
}

char* pop(Stack *s) {
    if (isEmpty(s)) return NULL;
    return s->data[(s->top)--];
}

void getTagName(char *input, char *tag) {
    int i = 0, j = 0;


    if (input[1] == '/')
        i = 2;
    else
        i = 1;


    while (input[i] != '>' && input[i] != '\0') {
        tag[j++] = input[i++];
    }
    tag[j] = '\0';
}

int main() {
    Stack s;
    init(&s);

    char str[1000];
    fgets(str, sizeof(str), stdin);

    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '<') {
            char temp[50];
            int j = 0;

            while (str[i] != '>' && str[i] != '\0') {
                temp[j++] = str[i++];
            }
            temp[j++] = '>';
            temp[j] = '\0';

            char tag[50];
            getTagName(temp, tag);

            if (temp[1] == '/') {
                char *topTag = pop(&s);
                if (topTag == NULL || strcmp(topTag, tag) != 0) {
                    printf("0");
                    return 0;
                }
            } else {
                push(&s, tag);
            }
        }
        i++;
    }

    if (isEmpty(&s))
        printf("1");
    else
        printf("0");

    return 0;
}
