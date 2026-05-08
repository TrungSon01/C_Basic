#include<math.h>
#include <stdio.h>
double findElementNearAverage(int size,double *A,double average){
    double mindiff = fabs(average - A[0]);
    double ElementNear ;
    for (int i=0;i<size;i++){
        if (fabs(average-A[i]) < mindiff) {
            mindiff = average-A[i];
            ElementNear = A[i];
        }
    }
    return ElementNear;
}
int main()
{
    double A[5], average =0;
    for (int i =0 ;i<5;i++){
        scanf("%lf",&A[i]);
        average = average + A[i];
    }
    average = average/5;
    double ElementNear = findElementNearAverage(5,A,average);
    printf("%lf",ElementNear);
    return 0;
}
