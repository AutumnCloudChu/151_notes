#include <iostream>
#include <queue>

namespace {

struct option {
    int gerb_cnt;
    int man_cnt;
    int gerb_stmn;
    int man_stmn;
    double escape_p;
};

class Creature {
 public:
  Creature(int stamina, int id): stamina(stamina), id(id) {}
  int attack() const { return (stamina % 2 == 0) ? (stamina / 2) : (stamina / 2 + 1); }
  virtual bool injured(int attack) { stamina -= attack; stamina = (stamina >= 0) ? stamina : 0; return true; }
  bool over() {return (stamina <= 0); }
  int get_stamina() { return stamina; }
  int get_id() { return id; }
 protected:
  int stamina;
  int id;
};

class Gerb: public Creature {
 public:
  Gerb(int stamina, int id): Creature(stamina, id) {}
};

class Human: public Creature {
 public:
  Human(int stamina, int id, double escape_p): Creature(stamina, id), escape_p(escape_p) {}
  bool injured(int attack) override { 
    if (static_cast<double>(rand() % 101) >= escape_p) {
        stamina -= attack;
        stamina = (stamina >= 0) ? stamina : 0;
        return true;
    }
    return false;
  }
 private:
  double escape_p;
};

class Fight {
 public:
  Fight(Human man, Gerb gerb): man(man), gerb(gerb) {}
  // true for human and false for gerb
  bool round();
  void set_human(Human new_man) { man = new_man; }
  void set_gerb(Gerb new_gerb) { gerb = new_gerb; }
 private:
  Human man;
  Gerb gerb;
};

bool Fight::round() {
    std::cout << "\n* Gerberan #" << gerb.get_id() << " (" << gerb.get_stamina() << ") vs. ";
    std::cout << "Human #" << man.get_id() << " (" << man.get_stamina() << "):\n";
    while (!man.over() && !gerb.over()){
        int attack = gerb.attack();
        bool status = man.injured(attack);
        std::cout << "+ Gerberan #" << gerb.get_id() << "'s attack ";
        if (status){
            std::cout << "succeeded: ";
        } else {
            std::cout << "failed: ";
        }
        std::cout << gerb.get_stamina() << "," << man.get_stamina() << "\n";
        if (man.over()){
            std::cout << "Gerberan #" << gerb.get_id() << " wins (" << gerb.get_stamina() << ")\n";
            return false;
        }
        attack = man.attack();
        status = gerb.injured(attack);
        std::cout << "+ Human #" << man.get_id() << "'s attack succeeded: ";
        std::cout << gerb.get_stamina() << "," << man.get_stamina() << "\n";
        if (gerb.over()){
            std::cout << "Human #" << man.get_id() << " wins (" << man.get_stamina() << ")\n\n";
            return true;
        }
    }
    if (man.over()){
        return false;
    }
    return true;
}

option get_input(){
    option options = {0, 0, 0, 0, 0.0};
    std::cout << "* Setup:\n+ Number of Gerberans: ";
    std::cin >> options.gerb_cnt;
    std::cout << "+ Maximal stamina level for Gerberans:";
    std::cin >> options.gerb_stmn;
    std::cout << "+ Number of Humans: ";
    std::cin >> options.man_cnt;
    std::cout << "+ Maximal stamina level for Humans: ";
    std::cin >> options.man_stmn;
    std::cout << "Dodge probability (percent): ";
    std::cin >> options.escape_p;
    return options;
}

}  // namespace

int main(){
    srand(static_cast<unsigned int>(time(NULL)));
    option options = get_input();
    std::cout << "\n\nAfter a long journey the " << options.man_cnt << " humans land on the unknown planet Gerber.\n";
    std::cout << "Unfortunately as soon as they exit the spacecraft " << options.gerb_cnt << " nasty Gerberians\n";
    std::cout << "attack them. A long and terrible war begins...\n\n";
    std::queue<Human> humans;
    std::queue<Gerb> gerbs;
    for (int i = 0; i < options.man_cnt; ++i){
        Human current(options.man_stmn, i + 1, options.escape_p);
        humans.push(current);
    }
    for (int i = 0; i < options.gerb_cnt; ++i){
        Gerb current(options.gerb_stmn, i + 1);
        gerbs.push(current);
    }
    Fight fight(humans.front(), gerbs.front());
    while (!humans.empty() && !gerbs.empty()){
        bool result = fight.round();
        if (result){
            gerbs.pop();
            fight.set_gerb(gerbs.front());
        } else {
            humans.pop();
            fight.set_human(humans.front());
        }
    }
    if (gerbs.empty() && humans.size() > 1){
        std::cout << "Human conquered the planet!!!\n";
    } else if (gerbs.size() < 1 && humans.size() < 1){
        std::cout << "Two species disappeared\n";
    } else {
        std::cout << "Gerberans protected their world successfully!!!\n";
    }
    return 0;
}
