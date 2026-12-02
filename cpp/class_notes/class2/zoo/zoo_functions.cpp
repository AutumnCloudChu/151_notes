#include <iostream>
#include "animal.h"
#include "people.h"

Zoo::Zoo(int s,string n) { 
	size = s; 
    a = new Animal*[size]; 
    b=Boss(n);
	for(int i = 0; i<size; i++) { 
		switch(i % 4) {
			case 0: 
                a[i] = new Cow; 
                break; 
            case 1: 
                a[i] = new SickCow; 
                break;
			case 2: 
                a[i]=new Monkey;
                break; 
            case 3: 
                a[i]=new Monkey(1);
                break;
		}
	}
}

Zoo::~Zoo() { 
	for(int i=0; i<size; i++) delete a[i]; 
	delete[] a; 
}
int Zoo::get_size() { 
    return size; 
}

Tamer* Zoo::get_tamer() { 
    return &t; 
}

void Zoo::apply_tamer_job(string n) { 
    t=b.hire_tamer(n); 
}

Boss* Zoo::get_boss() { 
    return &b; 
}

Animal *Zoo::get_animal(int i) { 
    return a[i]; 
}
