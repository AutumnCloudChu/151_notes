#ifndef ZOO_H_
#define ZOO_H_

class Cow{
    public:
        void speak();
        void eat();

        Cow(int f);
        ~Cow();
    private:
        int grass;
};
#endif  // ZOO_H_
