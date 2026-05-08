#include <stdio.h>

int main()
{
int n,A[n];
int sum =0;
scanf ("%d",&n);
for (int i=0;i<n;i++){
    scanf ("%d",&A[i]);
    sum = sum +A[i];
}
printf("%d",sum);
return 0;
}
