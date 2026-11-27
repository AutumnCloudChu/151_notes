#include <iostream>
using namespace std;

void TestInput() {
  int x = 0;
  do {
    cout << "Enter a number (-1 to quit): ";
    if (!(cin >> x)) {
      cin.clear();
      // first number decide at most how many chars are ignored
      cin.ignore(1000, '\n');
      cout << "Wrong input, try again.\n";
    } else {
      if (x != -1)
        cout << x << " was entered" << endl;
    }
  } while (x != -1);
  cout << "Exit" << endl;
}

int main() {
  TestInput();
  return 0;
}