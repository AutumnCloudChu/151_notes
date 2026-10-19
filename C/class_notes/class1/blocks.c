#include <stdio.h>

/*
a=a+1: a++
a=a-1: a--
others: x+=y; x-=y; x*=y; x/=y
*/


int main () {
    {
        int a=0;
        printf("%d ",a);
        }
    {
        double a=1.124;
        printf("%.lf ",a);
    }
    {
        char a='a';
        printf("%c ",a);
    }
// printf("%d",a); will be an error since a is not defined
// so, define a variable before use it
}