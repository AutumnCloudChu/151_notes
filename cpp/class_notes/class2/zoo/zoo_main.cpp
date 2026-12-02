#include <iostream>
#include "people.h"
#include "animal.h"

using std::cout;

int main () { 
	Zoo z(10,"Bob"); 
	cout << "Hi I'm " << z.get_boss()->get_name() << " the boss. ";
	z.apply_tamer_job("Mike"); 
	z.get_boss()->command(z.get_tamer(),", feed the animals!");
	for(int i=0; i<z.get_size(); i++) { 
		cout << "\n";
		z.get_tamer()->Feed(z.get_animal(i)); 
	}
}
