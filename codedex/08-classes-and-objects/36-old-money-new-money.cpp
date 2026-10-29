#include <iostream> 
#include <string> 

// Define class
class WealthyFamily {
  public: 
  std::string name;
  private:
  int networth;
};

int main() {
  WealthyFamily kennedys;
  // Attributes
  kennedys.name = "The Kennedys";
  // Output 
  std::cout << kennedys.name << ":\n";
  std::cout << "We prefer not to discuss such matters.";
}
