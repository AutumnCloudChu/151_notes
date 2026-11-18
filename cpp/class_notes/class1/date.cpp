#include <iostream>
#include <iomanip>
using namespace std;

void showDate(int m, int d, int y) {
    // set what to fill
	cout.fill('0');
    // output with according width, fill with '0'
	cout << setw(2) << m << '/' << setw(2) << d << '/' << setw(4) << y << endl;
}

int main(){
	showDate(6,19,2026);
    // output three digit, with demo round
    // "<<" and ">>" have different meaning with "shift"
	cout << setprecision(3) << 4221.2249 << endl; 
	cout << setprecision(3) << 4231.225 << endl;
}
