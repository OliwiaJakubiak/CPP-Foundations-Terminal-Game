#include <iostream>
#include <cstdlib>

int main() {
  // Random num seed
  srand(time(NULL));
  // Variables
  std::string navigation_boss = " ";
  bool game_running = true;
  bool in_combat = false;
  bool in_inventory = false;
  int current_room = 1;
  int navigation = 0;
  // Boss-specific variables
  int boss_entity = 0;
  // Combat-specific variables
  std::string entity_name = " ";
  std::string normal_loot = " ";
  std::string rare_loot = " ";
  // -- Player
  int combat_answer = 0;
  int health = 250;
  // -- Entity 
  int entity = 0;
  int entity_health = 0;
  int entity_attack_damage = 0;
  int entity_shield_damage = 0;
  // -- Chance 
  int entity_dodge_chance = 0;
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
        std::cout << "1) Pace Room\n2) Enter Next Room\n3) Check Inventory\n";
        std::cout << "Answer (Type corresponding number): ";
        std::cin >> navigation;
        // NAVIGATION OPTIONS
        if (navigation == 1) {
          // ROOM PACING 
          if (current_room == 1) {
            // ROOM 1 RELOAD
            entity = std::rand() % 2; // 0-1 Only Slimes
            if (entity == 1) {
              in_combat = true;        
            }
          }
          else if (current_room == 3) {
            // ROOM 3 RELOAD
            entity = std::rand() % 3; // 0-2 Slimes and Zombies
            if (entity == 1 || entity == 2) {
              in_combat = true;        
            }
          }
          else if (current_room == 5) {
            // ROOM 5 RELOAD
            entity = std::rand() % 4; // 0-3 Slimes, Zombies and Wisps
            if (entity == 1 || entity == 2 || entity == 3) {
              in_combat = true;        
            }
          }
        }
        else if (navigation == 2) {
          // ENTER NEXT ROOM
          current_room ++;
        }
        else if (navigation == 3) {
          // INVENTORY CHECK
          in_inventory = true;
        }
        else {
          std::cout << "Invalid selection\n";
          // Reset back to navigation loop
        }
      }
      // Room 2, 4 and 7 options
      else if (current_room == 2 || current_room == 4 || current_room == 6 || current_room == 7) {
        std::cout << "ROOM " << current_room << " \n" << "What would you like to do?\n";
        std::cout << "1) Pace Room\n2) Enter Next Room\n3) Enter Previous Room\n4) Check Inventory\n";
        std::cout << "Answer (Type corresponding number): ";
        std::cin >> navigation;
        // NAVIGATION OPTIONS
        if (navigation == 1) {
          // ROOM PACING 
          if (current_room == 2) {
            // ROOM 2 RELOAD
            entity = std::rand() % 2; // 0-1 Only Slimes
            if (entity == 1) {
              in_combat = true; 
            }
          }
          else if (current_room == 4) {
            // ROOM 4 RELOAD
            entity = std::rand() % 3; // 0-2 Slimes and Zombies 
            if (entity == 1 || entity == 2) {
              in_combat = true;
            }
          }
          else if (current_room == 6 || current_room == 7) {
            // ROOM 6 AND 7 RELOAD
            entity = std::rand() % 4; // 0-3 Slimes, Zombies and Wisps
            if (entity == 1 || entity == 2 || entity == 3) {
              in_combat = true;
            }
          }
        }
        if (navigation == 2 && current_room != 6 && current_room != 7) {
          // ENTER NEXT ROOM (With Prompt) (Rooms 2 and 4 mini boss)
          std::cout << "You hear a loud grumbling from the other side of the door...\n";
          std::cout << "Are you sure you'd like to proceed?\n";
          std::cout << "Answer ('Yes' or 'No'): ";
          std::cin >> navigation_boss;
          if (navigation_boss == "Yes") {
            if (current_room == 2) {
              current_room ++;
              boss_entity = 1;
              in_combat = true;
            }
            else if (current_room == 4) {
              current_room ++;
              boss_entity = 2;
              in_combat = true;
            }
          }
          else {
            // Resets back to the navigation loop 
          }
        }
        else if (navigation == 2 && current_room == 6) {
          // ENTER NEXT ROOM (Without Prompt) (Room 6)
          current_room ++;
        }
        else if (navigation == 2 && current_room == 7) {
          // ENTER NEXT ROOM (With Prompt) (Room 7 MAIN BOSS)
          std::cout << "You have a feeling you won't come back after this...\n";
          std::cout << "Are you ready?\n";
          std::cout << "Answer ('Yes' or 'No'): ";
          std::cin >> navigation_boss;
          if (navigation_boss == "Yes") {
            boss_entity = 3;
            in_combat = true;
          }
          else {
            // Resets back to the navigation loop 
          }
        }
        else if (navigation == 3) {
          // ENTER PREVIOUS ROOM
          current_room --;
        }
        else if (navigation == 4) {
          // INVENTORY CHECK
          in_inventory = true;
        }
        else {
          std::cout << "Invalid selection\n";
          // Reset back to navigation loop
        } 
      }
      if (in_combat) {
        // Combat logic
        // Variables that reset at each encounter 
        bool entity_defeated = false;
        int turn_count = 1;
        int player_attack = 10;
        // Assign variables based on entity
        if (entity == 1 && boss_entity == 0) {
          entity_name = "Slime";
          normal_loot = "Sticky Pebble (Ran% Escape)";
          rare_loot = "Stickier Rock (+5 ATK)";
          entity_health = 2;
          entity_attack_damage = 2; 
          entity_shield_damage = 0;
        }
        else if (entity == 2 && boss_entity == 0) {
          entity_name = "Zombie";
          normal_loot = "Wripped Bandage (+5 HP)";
          rare_loot = "Mottled Bone (+10 ATK)";
          entity_health = 5;
          entity_attack_damage = 5;
          entity_shield_damage = 0;
        }
        else if (entity == 3 && boss_entity == 0) {
          entity_name = "Wisp";
          normal_loot = "Smokey Essence (+10 DEF)";
          rare_loot = "Soul Essence (+999 ATK)";
          entity_health = 7;
          entity_attack_damage = 7;
          entity_shield_damage = 5;
        }
        // BOSS ENTITES
        else if (boss_entity == 1 && entity == 0) {
          entity_name = "Mutated Slime";
          entity_health = 100;
          entity_attack_damage = 10;
          entity_shield_damage = 7;
        }
        else if (boss_entity == 2 && entity == 0) {
          entity_name = "Zombie Soldier";
          entity_health = 200;
          entity_attack_damage = 20;
          entity_shield_damage = 10;
        }
        else if (boss_entity == 3 && entity == 0) {
          entity_name = "Wospo";
          entity_health = 500;
          entity_attack_damage = 10;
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
            // Check if inventory is empty or not
            if (inventory[0] == " " && inventory[1] == " " && inventory[2] == " ") {
              std::cout << "Your inventory is empty\n";
              turn_count ++;
            }
            else {
              std::cout << "Your Inventory\n";
              for (int i = 0; i < 3; i++) {
                std::cout << i+1 << ") " << inventory[i] << "\n";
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
                    else if (entity_name == "Wisp" ) {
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
                    else if (entity_name == "Mutated Slime" || entity_name == "Zombie Soldier" || entity_name == "Wospo") {
                      std::cout << "You did not manage to escape\n";
                      turn_count ++;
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
        }
        if (entity_defeated) {
          std::cout << entity_name << " has been defeated!\n";
          if (entity_name == "Slime" || entity_name == "Zombie" || entity_name == "Wisp") {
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
                  std::cout << "Added " << loot_item << " to inventory slot " << i+1 << "\n";
                  break;
                }
              }
              if (!item_added) {
                // If inventory is full 
                std::cout << "Inventory full! Discard and item?";
                // Display inventory
                std::cout << "Your Inventory\n"; 
                for (int i = 0; i < 3; i++) {
                  std::cout << i+1 << ") " << inventory[i] << "\n";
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
                entity = 0;
              }
              in_combat = false;
              entity = 0;
            }
            else {
              in_combat = false;
              entity = 0;
            }
          }
          else if (entity_name == "Mutated Slime" || entity_name == "Zombie Soldier")  {
            std::cout << "You have received a door key\n";
            std::cout << "You may proceed on\n";
            in_combat = false;
            boss_entity = 0;
          }
          else if (entity_name == "Wospo") {
            std::cout << "You have defeated all of the bosses!\n";
            std::cout << "CONGRATULATIONS, YOU WIN!";
            game_running = false;
          }
        }
      }
      if (in_inventory) {
        // Check if inventory is empty or not
        if (inventory[0] == " " && inventory[1] == " " && inventory[2] == " ") {
          std::cout << "Your inventory is empty\n";
          in_inventory = false;
        }
        else {
          // INVENTORY LOGIC 
          std::cout << "Your Inventory\n"; 
          for (int i = 0; i < 3; i++) {
            std::cout << i+1 << ") " << inventory[i] << "\n";
          }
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
                  in_inventory = false;
                }
                else {
                  std::cout << "Cannot use this item now\n";
                  in_inventory = false;
                }
              }
              else {
                std::cout << "Invalid selection\n";
                in_inventory = false;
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
              in_inventory = false;
            }
            else {
              std::cout << "Invalid selection\n";
              in_inventory = false;
            }
          }
          else if (inv_choice == 3) {
            // CLOSE INVENTORY
            in_inventory = false;
          }
        }
      }
      if (health <= 0) {
        std::cout << "Game Over :(";
        game_running = false;
      }
    }
  }
}
