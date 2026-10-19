#include <stdio.h>
#define COURSE "ENGR151"
#define POLITE
#define RUDE

// compiler will replace all 'COURSE' with 'ENGR151' automatically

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