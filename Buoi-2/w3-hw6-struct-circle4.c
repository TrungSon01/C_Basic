#include<stdio.h>
#include<math.h>
typedef struct point {
   int x;
   int y;
}point;

typedef struct circle {
    int x;
    int y;
    int r;
}circle;
//  hàm đếm số điểm nằm trong hoặc nằm trên ít nhất 1 đường tròn luôn luôn <= sizeOfPoint

int count(int size_of_point,int size_of_circle,point points[size_of_point], circle circles[size_of_circle]){
    int count =0;
    int space =0;
    for (int i=0;i< size_of_point;i++){
        // for 1 là lặp điểm
        for (int k = 0;k<size_of_circle;k++){
            // for 2 là lặp đường tròn
              // nếu khoảng cách từ tâm tới  2 điểm mà <= bán kính thì count +=1 và break;
               space = (circles[k].x - points[i].x)*(circles[k].x - points[i].x) + (circles[k].y - points[i].y)*(circles[k].y - points[i].y);
               if (sqrt(space) <= circles[k].r){
                   count++;
                    break;
               }
        }
    }
    return count;
}
int  main () {
    // độ dài cấu trúc
    int sizeOfpoint;
    scanf("%d",&sizeOfpoint);
    //khai báo cấu trúc
    point points[sizeOfpoint];
    // input của mảng points
    for (int i=0;i< sizeOfpoint;i++){
           scanf ("%d %d",&points[i].x, &points[i].y);
    }
    // độ dài mảng circle và khai báo 
    int sizeOfCircle;
    scanf ("%d",&sizeOfCircle);
    circle circles[sizeOfCircle];
    // đầu vào mảng struct circle
    for (int i=0;i<sizeOfCircle;i++){
        scanf("%d %d %d", &circles[i].x,&circles[i].y, &circles[i].r);
    }
    int result = count(sizeOfpoint,sizeOfCircle,points,circles);
    printf("%d",result);    
   
    return 0;
}