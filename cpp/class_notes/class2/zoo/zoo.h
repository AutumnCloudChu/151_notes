#ifndef ZOO_H_
#define ZOO_H_

class Cow {
    public:
        Cow(int f = 0);
        void speak();
        void eat();
        ~Cow();
    protected:
        int grass;
};

class SickCow: public Cow {
    public: 
        SickCow(int f = 0, int m = 0);
        void TakeMed();
    private:
        int med;
};

#endif  // ZOO_H_
