#include <iostream> 
#include <vector> 

int main() {
  std::vector<std::string> cart = {"🍕 Pepperoni pizza", "🥗 Garden salad", "🥤 Diet Coke"};
  // Adding a side
  cart.push_back("🥫 Marinara sauce");
  std::cout << cart.size() << "\n";
  std::cout << cart[0] << "\n";
  std::cout << cart[1] << "\n";
  std::cout << cart[2] << "\n";
  std::cout << cart[3] << "\n";
  // Removing the side 
  cart.pop_back();
  std::cout << cart.size() << "\n";
  std::cout << cart[0] << "\n";
  std::cout << cart[1] << "\n";
  std::cout << cart[2] << "\n";
}
