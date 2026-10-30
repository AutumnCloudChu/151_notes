#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIDES 6
#define ROLLS 1000

// this program is aimed at simulating dice game
int main() {
  // define i and res[6]
  int i, res[SIDES];
  // set random seed
  srand(time(NULL));
  // set all numbers in res becomes to 0
  for (i = 0; i < SIDES; i++)
    res[i] = 0;
  // random add
  for (i = 0; i < ROLLS; i++)
    res[rand() % SIDES]++;
  // print
  for (i = 0; i < SIDES; i++)
    printf("%d (%d)\t", i + 1, res[i]);
  printf("\n");
}