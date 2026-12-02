#ifndef PEOPLE_H_
#define PEOPLE_H_

#include <string>
#include "animal.h"
using std::string;

class Employee {
 public:
  string get_name();
 protected:
  void set_name(string Name);
  string name;
};

class Tamer: public Employee{
 public:
  Tamer(string = "John Doe");
  void Feed(Animal *a);
};

class Boss: public Employee {
 public:
  Boss(string = "John Doe");
  Tamer hire_tamer(string Name);
  void command(Employee *employee, string Name);
};

class Zoo {
 public: 
  Zoo(int, string); 
  ~Zoo(); 
  int get_size(); 
  Boss* get_boss();				
  Tamer* get_tamer(); 
  void apply_tamer_job(string); 
  Animal *get_animal(int i); 
 private: 
  int size; 
  Animal **a; 
  Tamer t; 
  Boss b;
};

#endif  // PEOPLE_H_