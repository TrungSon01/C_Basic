#include <stdio.h>

typedef struct circle{
   int x;
   int y;
   int r;
} Circle;

int count(int size, Circle circles[size]){

    int max = 0;

    for(int i=0;i<size;i++){

        int giao = 0;

        for(int j=0;j<size;j++){

            if(i==j) continue;

            int dx = circles[i].x - circles[j].x;
            int dy = circles[i].y - circles[j].y;

            int d2 = dx*dx + dy*dy;

            int rsum = circles[i].r + circles[j].r;
            int rdiff = circles[i].r - circles[j].r;

            if(d2 < rsum*rsum && d2 > rdiff*rdiff)
                giao++;
        }

        if(giao > max)
            max = giao;
    }

    return max;
}

int main(){

    int size;
    scanf("%d",&size);

    Circle circles[size];

    for(int i=0;i<size;i++)
        scanf("%d %d %d",&circles[i].x,&circles[i].y,&circles[i].r);

    printf("%d",count(size,circles));

    return 0;
}