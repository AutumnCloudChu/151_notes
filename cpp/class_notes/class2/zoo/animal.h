#ifndef ZOO_H_
#define ZOO_H_

class Animal {
 public:
  virtual void speak() = 0;
  virtual void eat() = 0;
  virtual ~Animal() = 0;
};

class Cow : public Animal {
 public:
  Cow(int f = 0);
  virtual void speak();
  void eat();

 protected:
  int grass;
};

class SickCow : public Cow {
 public:
  SickCow(int f = 0, int m = 0);
  void speak();
  void TakeMed();

 private:
  int med;
};

class Monkey : public Animal {
 public:
  Monkey(int f = 0);
  void speak();
  void eat();

 protected:
  int banana;
};

#endif // ZOO_H_
