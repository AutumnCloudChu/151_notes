#include "zoo.h"
#include <iostream>

int main () {
	Cow c1; SickCow c2(1); Cow *c3=&c2;
	c1.speak();c1.eat();c2.speak();c2.TakeMed();c3->speak();//c3->TakeMed;
}
