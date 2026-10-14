#include <iostream> 

int main() {
  for (int x = 99; x > 0; x--) {
    std::cout << x << " bottles of beer on the wall\n";
    std::cout << x << " bottles of beer\n";
    std::cout << "Take one down, pass it around\n";
  }
}
