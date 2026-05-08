#include <stdio.h>
#include <stdlib.h>

typedef struct point{
double x;
double y;
} point_t;

typedef struct circle{
point_t center;
double radius;
} circle_t;

char is_in_circle(point_t *p, circle_t *c){
     char yes = "YES";
     char no = "NO";
     double dx = p->x - c->center.x;
     double dy = p->y - c->center.y;

     if (dx*dx + dy*dy < c->radius) return yes;
     return no;
};

int main(){
   // input tam duong tron
   circle_t circle;
   scanf ("%lf %lf %lf",&circle.center.x,&circle.center.y,&circle.radius);
   point_t point;
   scanf ("%lf %lf",&point.x ,&point.y);
printf ("%s",is_in_circle(point,circle)); 
}