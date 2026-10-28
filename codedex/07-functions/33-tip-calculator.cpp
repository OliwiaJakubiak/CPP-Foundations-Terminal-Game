#include <iostream> 
//Product costs 50 

// Define tips menu function
void tips_menu() {
  std::cout << "Leave a tip?\n";
  std::cout << "15%\t" << "20%\t" << "25%\n";
  std::cout << "-- Custom --\n"; 
}
//Define tips calculator
double tips_calculator(double tip) {
  double answer = 0;
  answer = (tip / 100) * 50;
  return answer;
}
int main() {
  double tip;
  // Call tips menu
  tips_menu();
  std::cout << "Enter here: ";
  std::cin >> tip;
  // Call tips calculator
  std::cout << "\nTip Amount: " << tips_calculator(tip);
}
