#include <stdio.h>

int n, k;
int x[100];

void Try(int i) {
    for (int v = x[i - 1] + 1; v <= n - k + i; v++) {
        x[i] = v;

        if (i == k) {
            for (int j = 1; j <= k; j++) {
                printf("%d", x[j]);
            }
            printf("\n");
        } else {
            Try(i + 1);
        }
    }
}

int main() {
    scanf("%d %d", &k, &n);

    x[0] = 0;  
    Try(1);

    return 0;
}