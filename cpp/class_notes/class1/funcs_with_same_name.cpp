#include <iostream>
using namespace std;
double f(double a);
int f(int a);
int main(void) {
  cout << f(2) << endl;
  cout << f(2.3) << endl;
}
double f(double a) { return a; }
int f(int a) { return a; }