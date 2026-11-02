#include <iostream> 
#include <string> 

int main() {
  std::string name = "liw"; 
  int grade = 73;
  char hashtag = '#';
  double money = 25.01;
  // Outputting memory address
  std::cout << &name << "\n";
  std::cout << &grade << "\n";
  std::cout << &hashtag << "\n";
  std::cout << &money << "\n";  
}
