#include <iostream>
#include <cstdlib>
#include <string>

// Classes 
class Navigation {
  // Variables 
  public: 
  int current_room;
  bool starting_room; 
  // Methods
  void navigation_input() {
    int answer;
    std::cout << "ROOM: " << current_room << "\n" << "What would you like to do?\n";
    std::cout << "1) Pace Room\n" << "2) Enter Next Room\n" << (starting_room ? "" : "3) Enter Previous Room\n") << (starting_room ? "3) Check Inventory\n" : "4) Check Inventory\n");
    std::cout << "Answer (Type corresponding number): ";
    std::cin >> answer;
    if (answer == 1) {
      // Pace Room 
    } else if (answer == 2) {
      // Enter Next
    } else if (answer == 3) {
      // Enter Previous 
    } else if (answer == 4) {
      // Check inventory 
    } else {
      std::cout << "Invalid input\n";
    }
  }
  int pace() {
    if (current_room == 1 || current_room == 2 || current_room == 3) {
      entity = std::rand() % 100; // 80% Slimes, 20% Nothing
      return entity;
    }
  }
};


int main() {
  // Random num seed 
  srand(time(NULL));
  // Variables 
  bool game_running = true;

  // -- GAME LOOP -- 
  while (game_running) {

    // -- Room Navigation -- 
    if (!in_combat && !in_inventory && health > 0) {
    }
  }
}
