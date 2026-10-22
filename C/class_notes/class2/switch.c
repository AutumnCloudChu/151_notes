#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ACE 14
#define KING 13
#define QUEEN 12
#define JACK 11
int main () {
	int c; 
    srand(time(NULL)); // set random seed
    c=rand()%13+2; 
	switch (c) {
		case ACE: printf("Ace\n"); break;
		case KING: printf("King\n"); break;
        // if break is not added, it will execute statements below without checking
		case QUEEN: printf("Queen\n"); break;
		case JACK: printf("Jack\n"); break;
		default: printf("%d\n",c);
	}
}
// this program is to choose card randomly