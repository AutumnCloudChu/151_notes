/*
#include <stdio.h>
typedef struct _person {
  char* name;
  int age;
} person;
int main () {
  person al={"albert",32};
  person gil;
  gil.name="gilbert";
  gil.age=23;
  struct _person so={"sophie",56};
  printf("%s %d\n",al.name, al.age);
  printf("%s %d\n",gil.name, gil.age);
  printf("%s %d\n",so.name, so.age);
}
*/


#include <stdio.h>
typedef struct person {
  char* name; int age;
} person_t;
person_t older(person_t p, int a);
int main () {
  person_t al={"albert",32};
	al=older(al,10); 
	printf("%s %d\n",al.name,al.age);
}
person_t older(person_t p, int a) {
  printf("%s %d\n",p.name, p.age);
	p.age+=a;
	return p;
}