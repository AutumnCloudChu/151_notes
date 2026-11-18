#include <iostream>
using namespace std;
double f(double a);
int f(int a);
const char *f(const char *a){
    return a;
}

int main(void) {
  cout << f(2) << endl;
  cout << f(2.3) << endl << f("a")<< endl;
}

double f(double a) { 
    return a; 
}

int f(int a) { 
    return a; 
}
