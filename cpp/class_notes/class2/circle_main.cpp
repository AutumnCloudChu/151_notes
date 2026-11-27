#include <iostream>
#include "circle.h"
using namespace std;
int main () {
	float s1, s2;
	Circle circ1, circ2((float)3.1);
	circ1.move(12,0);
	s1=circ1.area(); s2=circ2.area();
	cout << "area: " << s1 << endl;
	cout << "area: " << s2 << endl;
	circ1.zoom(4.5);
//	cout << circ1.r <<endl;
	s1=circ1.area();
	cout << "area: " << s1 << endl;
}