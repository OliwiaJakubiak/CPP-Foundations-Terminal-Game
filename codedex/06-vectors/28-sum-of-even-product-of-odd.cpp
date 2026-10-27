#include <iostream> 
#include <vector>

// Sum = + 
// Product = *

int main() {
  int even_sum = 0;
  int odd_product = 1;

  std::vector<int> num = {2, 4, 3, 6, 1, 9, 8, 0, 8, 5, 7, 3, 3};
  // Check through the numbers first
  for (int i = 0; i < num.size(); i++) {
    // Checking even or odd
    if (num[i] % 2 == 0) {
      even_sum += num[i];
    }
    else {
      odd_product *= num[i];
    }
  }
  // Display
  std::cout << "The sum of even numbers: " << even_sum << "\n";
  std::cout << "The product of odd numbers: " << odd_product << "\n";
}
