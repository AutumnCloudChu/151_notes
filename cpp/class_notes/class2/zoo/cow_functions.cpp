#include "zoo.h"
#include <iostream>
using std::cout;

Cow::Cow(int f){
    grass = f;
}

Cow::~Cow(){}

void Cow::speak(){
    cout<<"Moo.\n";
}

void Cow::eat(){
    if (grass > 0){
        grass--;
        cout<<"Thanks I'm full\n";
    } else {
        cout<<"I'm hungry\n";
    }
}
