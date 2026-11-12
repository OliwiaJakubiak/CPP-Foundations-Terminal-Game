#include <iostream>
#include <random> // New method 
#include <string>
#include <vector>
#include <cstddef> // for std::size_t

// -- FUNCTIONS -- 

// Returns true or false percent (Yes or no checks)
bool chance (int percent) {
  static std::mt19937 engine{std::random_device{}()};
  std::uniform_int_distribution<int> roll(1, 100);
  return roll(engine) <= percent;
}

// Returns number from 1 to 100 (Exclusive outcomes)
int rollPercent() {
  static std::mt19937 engine{std::random_device{}()};
  std::uniform_int_distribution<int> roll(1, 100);
  return roll(engine);
} 

// -- CLASSES -- 

// NAVIGATION --
class Navigation {
  public: // Variables
  int current_room;
  bool starting_room; 
  int result;
  // METHODS
  // Main Navigation Method  
  void navigation_input() {
    int answer_nav;
    std::cout << "ROOM: " << current_room << "\n" << "What would you like to do?\n";
    std::cout << "1) Pace Room\n" << "2) Enter Next Room\n" << (starting_room ? "" : "3) Enter Previous Room\n") << (starting_room ? "3) Check Inventory\n" : "4) Check Inventory\n");
    std::cout << "Answer (Type corresponding number): ";
    std::cin >> answer_nav;
    if (answer_nav == 1) {
      pace(); // Pace Room 
    } else if (answer_nav == 2) {
      next_room(); // Next Room 
    } else if (answer_nav == 3) {
      // Enter Previous or Check Inventory
      if (!starting_room) {
        previous_room(); // Previous Room 
      } else {
        // Check Inventory 
      } 
    } else if (answer_nav == 4) {
      // Check Inventory 
      if (!starting_room) {
        // Check Inventory 
      } else {
        std::cout << "Invalid input\n"; // Invalid
      }
    } else {
      std::cout << "Invalid input\n";
    }
  }
  // Pace Room Method 
  bool pace() {
    result = rollPercent();
    // Rooms: 1, 2 and 3
    if (current_room >= 1 && current_room <= 3) {
      if (result <= 80) { // 80% Slime (1-80)
        std::cout << "A slime appeared!\n";
        return true;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return false;
      }
    // Rooms: 4, 5 and 6 
    } else if (current_room >= 4 && current_room <= 6) {
      if (result <= 50) { // 50% Slime (1-50)
        std::cout << "A slime appeared!\n";
        return true;
      } else if (result <= 80) { // 30% Zombie (51-80) 
        std::cout << "A zombie appeared!\n";
        return true;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return false;
      }
    // Rooms: 7, 8, 9 and 10
    } else if (current_room >= 7 && current_room <= 10) {
      if (result <= 40) { // 40% Slime (1-40)
        std::cout << "A slime appeared!\n";
        return true;
      } else if (result <= 70) { // 30% Zombie (41-70) 
        std::cout << "A zombie appeared!\n";
        return true;
      } else if (result <= 80) { // 10% Wisp (71-80)
        std::cout << "A wisp appeared!\n";
        return true;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return false;
      }
    } else {
      return false;
    }
  }
  // Next Room Method 
  int next_room() {
    current_room ++;
    return current_room;
  }
  // Previous Room Method
  int previous_room() {
    current_room --;
    return current_room;
  }
  // Check Inventory Method
};

// INVENTORY --
class Inventory {
  private: // Variables 
  std::vector<std::string> items;
  int answer_inv;
  public: 
  std::vector<std::string> slots = {"", ""}; // Base Amount
  // METHODS 
  // Display Inventory Method
  void display() const {
    if (isEmpty()) { // Empty Check
      std::cout << "Your inventory is empty.\n";
      return; // Don't continue the display method  
    }
    for (std::size_t i = 0; i < slots.size(); i++) {
      std::cout << "Slot " << i+1 << ": ";
      if (slots[i].empty()) {
        std::cout << "Empty\n";
      } else {
        std::cout << slots[i] << "\n";
      }
    }
    std::cout << "Choose an option: \n";
    std::cout << "1) Use Item\n2) Discard Item\n3) Close Inventory\n";
    std::cout << "Answer: ";
    std::cin >> answer_inv;
    if (answer_inv == 1) {
      // Use Item 
    } else if (answer_inv == 2) {
      // Discard Item
    } else if ( answer_inv == 3) {
      // Close Inventory
    } else {
      std::cout << "Invalid input\n";
    }
  }
  // Empty Inventory Check Method
  bool isEmpty() const {
    for (std::size_t i = 0; i < slots.size(); i++) {
      if (!slots[i].empty()) {
        return false; // Found an item 
      }
    }
    return true; // Checked every slot, all are empty 
  }
  // Use Item Method 
  // Discard Item Method 
};

int main() {
  // Game Loop
}
