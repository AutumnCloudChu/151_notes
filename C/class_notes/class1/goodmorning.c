#include <stdio.h>
#define COURSE "ENGR151"
// compiler will replace all 'COURSE' with 'ENGR151' automatically
#define POLITE
#define RUDE
/*
#define SPEAK(x) printf("good morning %s!\n",x)
bad way to define function
*/

void polite () {
// if polite is defined, then ...
#ifdef POLITE
	printf("good morning!\n");
#endif 
}

void rude () {
// if RUDE is not defined
#ifndef RUDE
	printf("good morning!\n");
#endif
}

int main (void) {
	printf("good morning %s!\n",COURSE);
    polite();
    rude();
	return 0;
}