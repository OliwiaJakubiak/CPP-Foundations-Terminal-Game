#include <iostream> 
#include <string> 

int main() {
  std::string name = "Norma Jeane Mortenson";
  std::string& nickname = name;
  nickname = "Marylin Monroe";
  std::cout << name << "\n"; // Output 
}
