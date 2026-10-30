#include <stdio.h>
void pointers();
int main() { pointers(); }
void pointers() {
  float x = 0.5;
  float *xp1;
  float **xp2 = &xp1;
  // xp1 is the pointer(address of x), xp2 is the pointer of xp1
  xp1 = &x;
  // (void *): turn float * or other something to void, to adapt to %p, which requires void
  printf("%p %p\n%lu\n%f ", (void *)xp1, (void *)&x, (long unsigned int)*xp2,
         **xp2);
  // **xp2 = *xp1 = x, i.e. * means turn address to value
  x = **xp2 + *xp1;
  printf("%f\n", x);
}