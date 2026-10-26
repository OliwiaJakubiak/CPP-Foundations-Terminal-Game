#include <iostream>
#include <vector> 

int main() {
  double total;
  std::vector<int> lemonade = {25, 28, 40, 85, 76};
  std::vector<double> sales = {75.50, 89.25, 60.00, 102.45, 95.10};

  std::cout << lemonade[4] << " ";
  std::cout << sales[4] << " ";

  total = sales[4] / lemonade[4];
  std::cout << total;
}
