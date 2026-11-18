/*
an array is defined by three parameters below:
a name
a size
data type of its elements
eg. int a[4]={1,2,3,4};
*/
#include <stdio.h>
/*
int main(){
    int a[4]={1,2,3,4};
    a[0]=0;
    a[1]=a[1]++;
    a[2]+=a[3];
    for (int i=0;i<4;i++){
        printf("%d\n",a[i]);
    }
    return 0;
}
*/

double average(int arr[], const size_t size);
int main() {
  int elem[5] = {1000, 2, 3, 17, 50};
  printf("%lf\n", average(elem, 5));
}

// calculate the mean of an array
double average(int arr[], const size_t size) {
  unsigned long i;
  double avg, sum = 0;
  for (i = 0; i < size; ++i) {
    sum += arr[i];
  }
  avg = sum / size;
  return avg;
}
