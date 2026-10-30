#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define DICE 10
#define SIDES 6
#define ROLLS 100000

int main() {
  int i, j, t, table[DICE][ROLLS], res[DICE * SIDES - DICE + 1];
  srand(time(NULL));
  memset(res, 0, (DICE * SIDES - DICE + 1) * sizeof(int));
  // generate all the points in advance
  for (i = 0; i < DICE; i++)
    for (j = 0; j < ROLLS; j++)
      table[i][j] = (rand() % SIDES) + 1;
  // count the sum
  for (i = 0; i < ROLLS; i++) {
    t = 0;
    for (j = 0; j < DICE; j++)
      t += table[j][i];
    res[t - DICE]++;
  }
  // display
  for (i = 0; i < DICE * SIDES - DICE + 1; i++)
    printf("%d (%d) ", i + DICE, res[i]);
  printf("\n");
}