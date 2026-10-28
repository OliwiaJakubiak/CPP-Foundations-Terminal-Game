#include <iostream>

// Define Function 
double distance(double miles) {
  double answer = 0;
  answer = miles * 1.609;
  return answer;
}

int main() {
  // Variables 
  double miles;
  // Enter miles value 
  std::cout << "Enter number of miles: ";
  std::cin >> miles;
  // Call function 
  std::cout << "\n" << miles << " miles is: " << distance(miles) << " in kilometers.";
}
