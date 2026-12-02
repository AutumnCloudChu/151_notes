#include "animal.h"
#include <iostream>
using std::cout;

Animal::~Animal(){}

Cow::Cow(int f): grass(f) {}

void Cow::speak() { cout << "Moo.\n"; }

void Cow::eat() {
  if (grass > 0) {
    grass--;
    cout << "Thanks I'm full\n";
  } else {
    cout << "I'm hungry\n";
  }
}

SickCow::SickCow(int f, int m): Cow(f), med(m){}

void SickCow::speak(){
   cout << "Ahem... Moo.\n";
}

void SickCow::TakeMed() {
  if (med > 0) {
    med--;
    cout << "I feel better\n";
  } else{
    cout << "I'm dying\n";
  }
}

Monkey::Monkey(int f): banana(f) {}

void Monkey::speak() { cout << "Hoo hoo hoo hoo\n";}

void Monkey::eat() {
	if(banana > 0) {
    banana--; 
    cout << "Give me another banana!\n";
  }
	else{ 
    cout << "Who took my banana?\n";
  }
}
