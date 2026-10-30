#include <stdio.h>
#include <stdlib.h>

typedef struct person {
  char *name;
  int age;
} person_t;

int main() {
  // define a person ya
  struct person ya = {
      .name = "Yann",
      .age = 12,
  };
  // assign memory of 3 person
  person_t *group = malloc(3 * sizeof(person_t));
  // set value for group[1]
  group->name = "gilbert";
  group->age = 34;
  // set value for group[2]
  *(group + 1) = (person_t){"joseph", 28};
  // set value for group[3]
  (*(group + 2)).name = "emily";
  (group + 2)->age = 42;
  printf("%s %d %lu\n", ya.name, ya.age, sizeof(struct person));
  printf("%s %d\n", (group + 1)->name, (group + 2)->age);
  free(group);
  return 0;
}