#include <stdio.h>
#define APBP1

int apbp1(float a,float b){
    float c=a+b+1+0.5;
    c = (int) c;
    return c;
}

int main(){
    float a,b;
    scanf("%f %f",&a,&b);
    printf("%d\n",apbp1(a,b));
    return 0;
}