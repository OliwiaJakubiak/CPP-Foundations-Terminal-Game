#include <iostream> 

int main() {
  int answer = 0;

  while (answer != 64) {
    std::cout << "Guess the number: ";
    std::cin >> answer;
  }
  std::cout << "You guessed it correct!";
}
