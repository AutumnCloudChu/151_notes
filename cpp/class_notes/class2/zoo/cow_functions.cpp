#include "zoo.h"
#include <iostream>
using std::cout;

Cow::Cow(int f) { grass = f; }

Cow::~Cow() {}

void Cow::speak() { cout << "Moo.\n"; }

void Cow::eat() {
  if (grass > 0) {
    grass--;
    cout << "Thanks I'm full\n";
  } else {
    cout << "I'm hungry\n";
  }
}

SickCow::SickCow(int f, int m) {
  grass = f;
  med = m;
}

void SickCow::TakeMed() {
  if (med > 0) {
    med--;
    cout << "I feel better\n";
  } else{
    cout << "I'm dying\n";
  }
}
