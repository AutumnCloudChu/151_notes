#include <stdio.h>
void swap(int *a, int *b);
int main() {
	int a=2, b=5;
    // input pointers of a and b
	swap(&a,&b);
	printf("a = %d, ",a);
	printf("b = %d\n",b);
	return 0;
}
void swap(int* a,int* b) {
    // temp equals to the pointer of a
	int temp=*a;
    // pointer of a is changed to the same as b
	*a=*b;
    // pointer of b is changed to the same as temp
	*b=temp;
}