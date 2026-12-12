#include <iostream>
#include <array>
#include <cstddef>
#include <stack>
#include <time.h>

namespace {

class Ticket {
 public:
  Ticket(size_t id, int size): id(id), size(size) {}
  int get_size() const { return size; }
  std::size_t get_id() const { return id; }
  void Print() const;
 private:
  std::size_t id;
  int size;
};

void Ticket::Print() const {
    std::cout << "number: " << id << ", luggage: " << size;
}

class Passenger {
 public:
  Passenger(size_t id, int size): ticket(id, size) {}
  int get_size() const { return ticket.get_size(); }
  size_t get_id() const { return ticket.get_id(); }
  void Print() const { ticket.Print(); }
 private:
  Ticket ticket;
};

class Bus {
 public:
  Bus(size_t seats, int capacity): seats(seats), capacity(capacity) {}
  bool board(Passenger to_be_board);
  void bus_go() const { std::cout << "* Bus full, now leaving...\n                Very very long journey\n* Bus arrived, please collect your luggages...\n"; }
  void drop();
  bool full();
 private:
  std::stack<Passenger> passengers;
  size_t seats;
  int capacity;
};

bool Bus::board(Passenger to_be_board){
    if (to_be_board.get_id() > seats){
        return false;
    }
    if (capacity >= to_be_board.get_size()){
        std::cout << "  + Passenger " << to_be_board.get_id() <<": ACCEPTED (";
        to_be_board.Print();
        std::cout << ")\n";
        capacity -= to_be_board.get_size();
        passengers.push(to_be_board);
        return true;
    }
    std::cout << "  - Passenger " << to_be_board.get_id() <<": REFUSED (";
    to_be_board.Print();
    std::cout << ", too big)\n";
    return false;
}

void Bus::drop() {
    while (!passengers.empty()){
        std::cout << "Goodbye passenger " << passengers.top().get_id() << " (";
        passengers.top().Print();
        std::cout << ")\n";
        passengers.pop();
    }
    std::cout << "* Cleaning the bus\\dots\n* Bus ready for another trip\n";
}

bool Bus::full() {
    if (passengers.size() >= seats || capacity <= 0){
        return true;
    }
    return false;
}

}  // namespace;

int main(){
    srand(static_cast<unsigned int> (time(NULL)));
    Bus bus(50, 200);
    size_t id = 0;
    while (!bus.full()){
        Passenger current(id + 1, rand()%10 + 1);
        if (bus.board(current)){
            ++id;
        }
    }
    bus.bus_go();
    bus.drop();
    return 0;
}