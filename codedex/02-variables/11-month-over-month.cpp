#include <iostream> 

int main() {
  int month1;
  int month2;

  std::cout << "Enter Month 1: ";
  std::cin >> month1;
  std::cout << "Enter Month 2: ";
  std::cin >> month2;

  double MoM = ((month2 - month1) / month1) * 100;
  std::cout << MoM;
}
