#include <iostream>
#include <cstdlib>

int main() {
  // Random num seed
  srand(time(NULL));
  // Variables
  bool game_running = true;
  bool in_combat = false;
  bool in_inventory = false;
  int current_room = 1;
  int navigation = 0;
  int combat_answer = 0;
  int entity = 0;
  int health = 250;
  int turn_count = 1;
  int entity_choice_chance = 0;
  int entity_attack_damage = 0;
  std::string entity_name = " ";
  std::string entity_choice = " ";
  
  std::cout << "You have found yourself in a mysterious place\n";
  // GAME LOOP
  while (game_running) {
    // NAVIGATION LOOP (Out of combat and inventory)
    if (!in_combat && !in_inventory) {
      if (current_room == 1 || current_room == 3 || current_room == 5) {
        // Room 1, 3 and 5 options
        std::cout << "ROOM " << current_room << " \n" << "What would you like to do?\n";
        std::cout << "1) Pace Room\n2) Enter next room\n3) Check Inventory\n";
        std::cout << "Answer (Type corresponding number): ";
        std::cin >> navigation;
        // NAVIGATION OPTIONS
        if (navigation == 1) {
          // ROOM PACING 
          if (current_room == 1) {
            // ROOM 1 RELOAD
            std::cout << "Reload\n"; // Debug
            entity = std::rand() % 2; // 0-1 Only Slimes
            std::cout << "Entity number: " << entity << std::endl; // Debug
            if (entity == 1) {
              in_combat = true;        
            }
          }
          else if (current_room == 3) {
            // ROOM 3 RELOAD
            std::cout << "Reload\n"; // Debug
            entity = std::rand() % 3; // 0-2 Slimes and Zombies
            std::cout << "Entity number: " << entity << std::endl; // Debug
            if (entity == 1 || entity == 2) {
              in_combat = true;        
            }
          }
          else if (current_room == 5) {
            // ROOM 5 RELOAD
            std::cout << "Reload\n"; // Debug
            entity = std::rand() % 4; // 0-3 Slimes, Zombies and Wisps
            std::cout << "Entity number: " << entity << std::endl; // Debug
            if (entity == 1 || entity == 2 || entity == 3) {
              in_combat = true;        
            }
          }
        }
        if (navigation == 2) {
          // ENTER NEXT ROOM
          current_room ++;
        }
        if (navigation == 3) {
          // INVENTORY CHECK
          in_inventory = true;
        }
      }
      if (in_combat) {
        // Combat logic
        std::cout << "In Combat\n"; // Debug
        // Entity Name
        if (entity == 1) {
          entity_name = "Slime";
        }
        else if (entity == 2) {
          entity_name = "Zombie";
        }
        else if (entity == 3) {
          entity_name = "Wisp";
        }
        std::cout << "A " << entity_name << " has appeared!\nWhat would you like to do?\n";
        // COMBAT LOOP
        while (in_combat) {
          // ENTITY COMBAT LOOP
          if (turn_count > 1) {
            if (entity_choice_chance == 1) {
              entity_choice = "Attack";
              std::cout << entity_name << "chose " << entity_choice << " \n";
              // Entity attack stats 
              if (entity == 1) {
                entity_attack_damage = 2; // Slimes
              }
              else if (entity == 2) {
                entity_attack_damage = 5; // Zombies
              }
              else if (entity == 3) {
                entity_attack_damage = 7; // Wisps 
              }
              std::cout << "You have lost " << entity_attack_damage << "HP\n";
              health -= entity_attack_damage; // Health variable update
              if (health <= 0) {
                std::cout << "Game Over :(";
                game_running = false;
              }
            }
            else if (entity_choice_chance == 2) {
              entity_choice = "Dodge";
            }
          }
          std::cout << "Turn: " << turn_count << " \n";
          std::cout << "Current HP: " << health << " \n";
          std::cout << "1) Attack\n 2) Shield\n 3) Heal\n 4) Escape\n 5) Check Inventory\n";
          std::cout << "Answer: ";
          std::cin >> combat_answer;
          std::cout << combat_answer; // Debug
        }
      }
      if (in_inventory) {
        // Inventory logic
        std::cout << "In Inventory\n"; // Debug
      }
    }
  }
}
