#include <fstream>
#include <iostream>
#include <string>
using namespace std;
void FileIO() {
  string s;
  ifstream a("5.txt");
  ofstream b("2.txt", ios::app);
  if (a.is_open() && b.is_open()) {
    while (getline(a, s)) {
      b << s << endl;
      cout << s;
    }
    b.close();
    a.close();
  } else
    cerr << "Unable to open the file(s)\n";
}
int main() {
  FileIO();
  return 0;
}
