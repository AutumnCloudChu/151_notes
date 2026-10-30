#include <stdio.h>
#include<stdlib.h>
void str_ptr();
int main () {
	str_ptr();
}
void str_ptr(){
	char a[]="goop morn!";
	char* p="Good morning!";
	printf("%c %c\n",a[0], *p);
	a[0]='t'; //*p='t';
	p=a;//a=p; p=a[0]; p=&a;
	p+=1; //a++;
	printf("%c %c %lu %lu\n",a[0], *p,sizeof(a), sizeof(p));
//free(p); 
}