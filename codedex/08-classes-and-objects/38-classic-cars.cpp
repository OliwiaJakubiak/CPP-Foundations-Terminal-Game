#include <iostream> 

// Define class 
class Car {
public:
  std::string brand;
  std::string model;
  int year;
  bool classic;
  // Constructor
  Car(std::string b, std::string m, int y, bool c) {
    brand = b;
    model = m;
    year = y;
    classic = c;
  }
};

int main() {
  // Run constructor
  Car ford("Ford", "Mustang", 1965, true);
  Car jaguar("Jaguar", "E-Type", 1961, true);
}
