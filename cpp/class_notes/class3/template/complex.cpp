#include <iostream>
using namespace std;

namespace{
template <class TYPE>
class Complex{
 public:
  Complex(){ R = I = (TYPE)0; }
  Complex(TYPE real, TYPE img) {R=real;I=img;}
  void PrintComplex() {cout<<R<<'+'<<I<<"i\n";}
 private:
  TYPE R, I;
};

typedef Complex<char> CComplex ;

}  // namespace

int main () {
	Complex<double> a(3.123,4.9876); a.PrintComplex();
	Complex<int> b; b = Complex<int>(3,4);
	b.PrintComplex();
	CComplex c('a','b'); c.PrintComplex();
}