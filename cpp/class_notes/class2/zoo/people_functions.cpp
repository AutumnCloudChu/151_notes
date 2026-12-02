#include <iostream>
#include "people.h"
#include "animal.h"

using std::cout;

void Employee::set_name(string Name) {
    name = Name;
}
string Employee::get_name() { return name; }

Tamer::Tamer(string n) { 
    Employee::set_name(n); 
}

void Tamer::Feed(Animal *a) { a->speak(); a->eat(); }

Boss::Boss(string n) {
    set_name(n);
}

Tamer Boss::hire_tamer(string n) { 
	Tamer t(n); 
	cout << "Welcome to " << n << ", our new tamer.\n"; return t;
}
void Boss::command(Employee* e, string order) { 
	cout << e->get_name() << order << "\n"; 
}