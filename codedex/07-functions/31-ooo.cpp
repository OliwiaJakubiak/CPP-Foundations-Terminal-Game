#include <iostream> 

// Define Function 
void ooo_message(std::string date) {
  std::cout << "Thank you for your email.\n";
  std::cout << "I am currently out of the office and will be back " << date << ".\n";
  std::cout << "I will respond as soon as I can upon my return.\n";
}

int main() {
  // Call Function
  ooo_message("2nd November 2026");
}
