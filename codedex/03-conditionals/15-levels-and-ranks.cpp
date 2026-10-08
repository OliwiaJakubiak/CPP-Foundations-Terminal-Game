#include <iostream> 

int main() { 
  int level = 2;

  if (level >= 21) {
    std::cout << "💎 Diamond Rank\n";
  }
  else if (level >= 16) {
    std::cout << "🏅 Platinum Rank\n";
  }
  else if (level >= 11) {
    std::cout << "🥇 Gold Rank\n";
  }
  else if (level >= 6) {
    std::cout << "🥈 Silver Rank\n";
  }
  else {
    std::cout << "🥉 Bronze Rank\n";
  }
}
