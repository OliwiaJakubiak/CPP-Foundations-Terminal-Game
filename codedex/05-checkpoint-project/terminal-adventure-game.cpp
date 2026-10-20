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
  int entity_dodge_chance = 0;
  // Combat-specific variables
  std::string entity_name = " ";
  std::string normal_loot = " ";
  std::string rare_loot = " ";
  int entity_health = 0;
  int entity_attack_damage = 0;
  int entity_shield_damage = 0;
  int loot_drop_chance = 0;
  int escape_chance = 0;
  int rare_loot_chance = 0;
  // Inventory-specific variables
  std::string inventory[3] = {" ", " ", " "};
  std::string item = " ";
  std::string loot_item = " ";
  bool item_added = false;
  int inv_choice = 0;
  int item_choice = 0;
  int discard_choice = 0;
  
  std::cout << "You have found yourself in a mysterious place\n";
  // GAME LOOP
  while (game_running) {
    // NAVIGATION LOOP (Out of combat and inventory)
    if (!in_combat && !in_inventory && health > 0) {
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
        // Variables that reset at each encounter 
        bool entity_defeated = false;
        int turn_count = 1;
        int player_attack = 10;
        // Assign variables based on entity
        if (entity == 1) {
          entity_name = "Slime";
          normal_loot = "Sticky Pebble (Ran% Escape)";
          rare_loot = "Stickier Rock (+5 ATK)";
          entity_health = 2;
          entity_attack_damage = 2; 
          entity_shield_damage = 0;
        }
        else if (entity == 2) {
          entity_name = "Zombie";
          normal_loot = "Wripped Bandage (+5 HP)";
          rare_loot = "Mottled Bone (+10 ATK)";
          entity_health = 5;
          entity_attack_damage = 5;
          entity_shield_damage = 0;
        }
        else if (entity == 3) {
          entity_name = "Wisp";
          normal_loot = "Smokey Essence (+10 DEF)";
          rare_loot = "Soul Essence (+999 ATK)";
          entity_health = 7;
          entity_attack_damage = 7;
          entity_shield_damage = 5;
        }
        std::cout << "A " << entity_name << " has appeared!\nWhat would you like to do?\n";
        // COMBAT LOOP
        while (in_combat && !entity_defeated) {
          std::cout << "Turn: " << turn_count << " \n";
          std::cout << "Current HP: " << health << " \n";
          std::cout << "Current " << entity_name << " HP: " << entity_health << " \n";
          std::cout << "1) Attack\n 2) Shield\n 3) Check Inventory\n 4) Escape\n";
          std::cout << "Answer: ";
          std::cin >> combat_answer;
          std::cout << combat_answer; // Debug
          // COMBAT OPTIONS
          if (combat_answer == 1) {
            // ATTACK
            entity_dodge_chance = std::rand() % 2; // 0 = no dodge, 1 = dodge
            if (entity_dodge_chance == 0) {
              entity_health -= player_attack;
              if (entity_health <= 0) {
                entity_defeated = true; 
              }
              else if (entity_health > 0) {
                std::cout << entity_name << " lost " << player_attack << " HP\n"; 
                std::cout << entity_name << " attacked!\n";
                std::cout << "You have lost " << entity_attack_damage << " HP\n";
                health -= entity_attack_damage; // Health variable update 
                turn_count ++;
              }
            }
            else if (entity_dodge_chance == 1) {
              std::cout << entity_name << " dodged the attack!\n";
              std::cout << entity_name << " took no damage\n";
              turn_count ++;
            }
          }
          else if (combat_answer == 2) {
            // SHIELD
            std::cout << "You shielded!\n";
            std::cout << "You have lost " << entity_shield_damage << " HP\n";
            health -= entity_shield_damage; // Health variable update
            turn_count ++;
          }
          else if (combat_answer == 3) {
            // CHECK INVENTORY
            std::cout << "Your Inventory\n";
            for (int i = 0; i < 3; i++) {
              std::cout << i+i << ") " << inventory[i] << "\n";
            }
            // Options
            std::cout << "Choose an option: \n";
            std::cout << "1) Use item\n2) Leave\n";
            std::cout << "Answer: ";
            std::cin >> inv_choice;
            if (inv_choice == 1) {
              // Use
              std::cout << "Select an item to use: ";
              std::cin >> item_choice;
              if (item_choice >= 1 && item_choice <= 3 && inventory[item_choice - 1] != " ") {
                item = inventory[item_choice - 1];
                // ITEM OPTIONS
                std::cout << "You used a " << item << ".\n";
                inventory[item_choice - 1] = " "; // Remove the item
                // Slime Items
                if (item == "Sticky Pebble (Ran% Escape)") {
                  if (entity_name == "Slime" || entity_name == "Zombie") {
                    std::cout << "You managed to escape!\n";
                    in_combat = false;
                  }
                  else if (entity_name == "Wisp") {
                    escape_chance = std::rand() % 2; // 0 = did not escape, 1 = escaped
                    if (escape_chance == 0) {
                      std::cout << "You did not manage to escape\n";
                      turn_count ++;
                    }
                    else {
                      std::cout << "You managed to escape!\n";
                      in_combat = false;
                    }
                  }
                }
                else if (item == "Stickier Rock (+5 ATK)") {
                  player_attack += 5;
                  entity_dodge_chance = std::rand() % 2; // 0 = no dodge, 1 = dodge
                  if (entity_dodge_chance == 0) {
                    entity_health -= player_attack;
                    if (entity_health <= 0) {
                      entity_defeated = true; 
                    }
                    else if (entity_health > 0) {
                      std::cout << entity_name << " lost " << player_attack << " HP\n"; 
                      std::cout << entity_name << " attacked!\n";
                      std::cout << "You have lost " << entity_attack_damage << " HP\n";
                      health -= entity_attack_damage; // Health variable update 
                      player_attack = 10; // Player attack reset 
                      turn_count ++;
                    }
                  }
                  else if (entity_dodge_chance == 1) {
                    std::cout << entity_name << " dodged the attack!\n";
                    std::cout << entity_name << " took no damage\n";
                    turn_count ++;
                  }  
                }
                else if (item == "Wripped Bandage (+5 HP)") {
                  health += 5; // Health variable update
                  turn_count ++;
                }
                else if (item == "Mottled Bone (+10 ATK)") {
                  player_attack += 10;
                  entity_dodge_chance = std::rand() % 2; // 0 = no dodge, 1 = dodge
                  if (entity_dodge_chance == 0) {
                    entity_health -= player_attack;
                    if (entity_health <= 0) {
                      entity_defeated = true; 
                    }
                    else if (entity_health > 0) {
                      std::cout << entity_name << " lost " << player_attack << " HP\n"; 
                      std::cout << entity_name << " attacked!\n";
                      std::cout << "You have lost " << entity_attack_damage << " HP\n";
                      health -= entity_attack_damage; // Health variable update 
                      player_attack = 10; // Player attack reset 
                      turn_count ++;
                    }
                  }
                  else if (entity_dodge_chance == 1) {
                    std::cout << entity_name << " dodged the attack!\n";
                    std::cout << entity_name << " took no damage\n";
                    turn_count ++;
                  }  
                }
                else if (item == "Smokey Essence (+10 DEF)") {
                  entity_shield_damage -= 10;
                  if (entity_shield_damage <= 0) {
                    entity_shield_damage = 0;
                  }
                  std::cout << "You have lost " << entity_shield_damage << " HP\n";
                  health -= entity_shield_damage; // Health variable update
                  // Resetting the shield variables
                  if (entity_name == "Slime" || entity_name == "Zombie") {
                    entity_shield_damage = 0;
                  }
                  else if (entity_name == "Wisp") {
                    entity_shield_damage = 5;
                  }
                  turn_count ++;
                }
                else if (item == "Soul Essence (+999 ATK)") {
                  player_attack += 999;
                  entity_health -= player_attack;
                  std::cout << entity_name << " lost " << player_attack << " HP\n";
                  player_attack = 10; // Player attack reset
                  entity_defeated = true;
                }
              }
            }
          }
        }
        if (entity_defeated) {
          std::cout << entity_name << " has been defeated!\n";
          // Loot drops
          loot_drop_chance = std::rand() % 2; // 0 = no loot, 1 = loot
          if (loot_drop_chance == 1) {
            rare_loot_chance = std::rand() % 2; // 0 = normal, 1 = rare
            // Normal or rare setting 
            if (rare_loot_chance == 0) {
              loot_item = normal_loot;
            }
            else {
              loot_item = rare_loot;
            }
            // LOOT INVENTORY
            std::cout << entity_name << " dropped: " << loot_item << "\n";
            // Find first empty slot
            for (int i = 0; i < 3; i++) {
              if (inventory[i] == " ") {
                inventory[i] = loot_item;
                item_added = true;
                std::cout << "Added " << loot_item << " to inventory slot " << i+i << "\n";
                break;
              }
            }
            if (!item_added) {
              // If inventory is full 
              std::cout << "Inventory full! Discard and item?";
              // Display inventory
              std::cout << "Your Inventory\n"; 
              for (int i = 0; i < 3; i++) {
                std::cout << i+i << ") " << inventory[i] << "\n";
              }
              std::cout << "Answer (Enter slot number ('1'-'3') or '0' to skip): "; 
              std::cin >> discard_choice;
              // Discarding and replacing
              if (discard_choice > 0 && discard_choice <=3) {
                inventory[discard_choice - 1] = loot_item;
                std::cout << "Discarded item in slot: " << discard_choice << " and added: " << loot_item << "\n";
              }
              else {
                std::cout << "Loot abandoned\n";
              }
              in_combat = false;
            }
          }
          else {
            in_combat = false;
          }
        }
      }
      if (in_inventory) {
        // Inventory logic
        std::cout << "Your Inventory\n"; 
        for (int i = 0; i < 3; i++) {
          std::cout << i+i << ") " << inventory[i] << "\n";
        }
        // OPTIONS
        std::cout << "Choose an option: \n";
        std::cout << "1) Use item\n2) Discard item\n3) Leave\n";
        std::cout << "Answer: ";
        std::cin >> inv_choice;
        if (inv_choice == 1) {
          // USE ITEM
          std::cout << "Select an item to use: ";
          std::cin >> item_choice;
          if (item_choice >= 1 && item_choice <= 3 && inventory[item_choice - 1] != " ") {
            item = inventory[item_choice - 1];
            // Check if healing or not
            if (item == "Wripped Bandage (+5 HP)") {
              if (health < 250 && health > 0) {
                std::cout << "You used a " << item << ".\n";
                inventory[item_choice - 1] = " "; // Remove the item from the slot
                health += 5;
                if (health > 250) {
                  health = 250; // To not excede health cap
                }
              }
              else {
                std::cout << "Cannot use this item now\n";
              }
            }
            else {
              std::cout << "Invalid selection\n";
            }
          }
        }
        else if (inv_choice == 2) {
          // DISCARD ITEM
          std::cout << "Select an item to discard: ";
          std::cin >> discard_choice;
          if (discard_choice >= 1 && discard_choice <= 3 && inventory[discard_choice - 1] != " ") {
            std::cout << "Discarded " << inventory[discard_choice - 1] << ".\n";
            inventory[discard_choice - 1] = " ";
          }
          else {
            std::cout << "Invalid selection\n";
          }
        }
        else if (inv_choice == 3) {
          // CLOSE INVENTORY
          in_inventory = false;
        }
      }
      if (health <= 0) {
        std::cout << "Game Over :(";
        game_running = false;
      }
    }
  }
}
