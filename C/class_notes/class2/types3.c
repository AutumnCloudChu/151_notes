/*
type casting
eg. float to int: float a=4.8; int b=(int) a;
int to char: int a=42; char b=(char) a;
*/

#include <stdio.h>
int main(){
    float c =4.8; printf("%d\n", (int) c);
    int f=42; printf("%c\n",(char)f); // outcome is *
    double a=487511234.7103;
    char b=(char)a;
    printf("%c, %lf\n",b,a); // b cannot be displayed due to a is too big
    int d=311; float e=(float) d;
    printf("%d %f\n",d,e);
    printf("%c\n",d); // outcome is 7
    return 0;
}