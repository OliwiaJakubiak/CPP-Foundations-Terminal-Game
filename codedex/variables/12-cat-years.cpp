#include <iostream>

int main() {
  // Welcome to the Cat Years program! This only works for cats older than 2 years old.
  int age;

  std::cout << "Enter your cat's age: ";
  std::cin >> age;

  double human_age = ((age - 2) * 4) + 24;
  std::cout << human_age;
}
