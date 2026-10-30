#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define DICE 4
#define SIDES 10
#define ROLLS 100000

// this program is aimed at simulating 4 dice with 10 sides, the distribution of the sum of their points
int main() {
  // set all equals to 0
  int i, j, t, res[DICE * SIDES - DICE + 1] = {0};
  srand(time(NULL));
  for (i = 0; i < ROLLS; i++) {
    t = 0;
	// initial sum=0
    for (j = 0; j < DICE; j++)
	  // get a sum
      t += rand() % SIDES;
	// count that sum
    res[t]++;
  }
  // display
  for (i = 0; i < DICE * SIDES - DICE + 1; i++) {
    printf("%d (%d)  ", i + DICE, res[i]);
  }
  printf("\n");
}

