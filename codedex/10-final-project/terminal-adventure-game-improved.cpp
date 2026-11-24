#include <iostream>
#include <random> // New method for % chances 
#include <string>
#include <vector>
#include <cstddef> // for std::size_t

// -- ENUMS AND STRUCTS -- 

// Item Types 
enum class ItemType {
  Healing,
  Attack,
  Defense,
  Escape
};

// Use Item Rule
enum class UseRule {
  Anytime,
  Combat
};

// Combat Type 
enum class CombatType {
  Normal,
  MiniBoss1,
  MiniBoss2,
  MainBoss,
  SecretBoss
};

// Encounter Type
enum class Encounter {
  None,
  Slime,
  Zombie,
  Wisp,
  MutatedSlime,
  ZombieSoldier,
  Wospo,
  SecretBoss
};

// Item data 
struct Item {
  std::string name;
  std::string description;
  std::string rarity;
  // Rules 
  ItemType type;
  UseRule use_rule;
  // Values
  int amount;
};

// Enemy Data
struct Enemy {
  std::string name;
  int health;
  int attack;
  int crit_attack;
  // Rates
  int ambush_chance;
  int dodge_chance;
  int crit_chance;
  // Player Rates 
  int Pcrit_chance;
  int Pescape_chance;
  int Pitem_escape_chance;
  CombatType type;
  Encounter random_encounter;
};

struct LootTable {
  Encounter enemy;
  int drop_chance; // Chance that any item drops 
  int rare_chance; // Chance that rare item drops (if an item drops)
  std::size_t common_item; // Index into item_catalog 
  std::size_t rare_item; // Index into item_catalog 
};

// -- ITEM DATA --

const std::vector<Item> item_catalog = { // const so code cannot change it
  // Slime Drops 
  {"Sticky Pebble", "Throw it at enemies to distract them", "Common", ItemType::Escape, UseRule::Combat, 0},
  {"Sticker Rock", "Attach it to your weapon to raise attack power", "Rare", ItemType::Attack, UseRule::Combat, 5},
  // Zombie Drops 
  {"Wripped Bandage", "Wrap remains to soothe your wounds", "Common", ItemType::Healing, UseRule::Anytime, 5},
  {"Mottled Bone", "Use this fragile weapon once for a stronger hit", "Rare", ItemType::Attack, UseRule::Combat, 10},
  // Wisp Drops 
  {"Smokey Essence", "Throw it infront of you to disorient the enemy and avoid attacks", "Common", ItemType::Defense, UseRule::Combat, 10},
  {"SOUL ESSENCE", "Corrupt your enemies soul.", "Rare", ItemType::Attack, UseRule::Combat, 999}
};

// -- ENEMY DATA -- 
const std::vector<Enemy> enemy_list = {
  // Normal Enemies 
  {"Slime", 7, 5, 10, 30, 0, 10, 70, 90, 100, CombatType::Normal, Encounter::Slime},
  {"Zombie", 15, 20, 25, 50, 10, 30, 50, 70, 80, CombatType::Normal, Encounter::Zombie},
  {"Wisp", 35, 30, 40, 50, 30, 50, 50, 30, 50, CombatType::Normal, Encounter::Wisp},
  // Bosses
  {"Mutated Slime", 70, 10, 15, 0, 0, 10, 70, 0, 0, CombatType::MiniBoss1, Encounter::MutatedSlime},
  {"Zombie Soldier", 130, 20, 30, 0, 20, 30, 50, 0, 0, CombatType::MiniBoss2, Encounter::ZombieSoldier},
  {"Wospo", 200, 10, 40, 0, 30, 30, 30, 0, 0, CombatType::MainBoss, Encounter::Wospo},
  // Secret boss
  {"SL00MP13", 300, 30, 50, 0, 10, 50, 50, 0, 0, CombatType::SecretBoss, Encounter::SecretBoss}
};

// -- LOOT TABLE DATA --
const std::vector<LootTable> loot_tables = {
  {Encounter::Slime, 90, 30, 0, 1},
  {Encounter::Zombie, 80, 30, 2, 3},
  {Encounter::Wisp, 41, 1, 4, 5}
};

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

// Enemy look up 
const Enemy* get_enemy(Encounter encounter) {
  if (encounter == Encounter::None) {
    return nullptr; // If encounter type is none return
  }
  // Check through enemy_list to find enemy
  for (const Enemy& enemy : enemy_list) { 
    if (enemy.random_encounter == encounter) {
      return &enemy; // Found matching enemy
    }
  }
  return nullptr; // No matching enemy
}

// Loot look up
const LootTable* get_loot_table(Encounter encounter) {
  for (const LootTable& table : loot_tables) {
    if (table.enemy == encounter) {
      return &table;
    }
  }
  return nullptr;
}

// -- CLASSES -- 

// INVENTORY --
class Inventory {
private:
  // Variables 
  std::vector<Item> slots = {Item{}, Item{}}; // Base Amount
  // -- 
  // EMPTY INV CHECK METHOD
  bool isEmpty() const {
    for (std::size_t i = 0; i < slots.size(); i++) {
      if (!slots[i].name.empty()) {
        return false; // Found an item 
      }
    }
    return true; // Checked every slot, all are empty 
  }
public:  
  // DISPLAY INV METHOD 
  int display_inventory() {
    // Variables 
    int answer_inv;
    // --
    if (isEmpty()) { // Empty Check
      std::cout << "Your inventory is empty.\n";
      return 0; // Don't continue the display method  
    }
    // Showing the slots
    for (std::size_t i = 0; i < slots.size(); i++) {
      std::cout << "Slot " << i+1 << ": ";
      if (slots[i].name.empty()) {
        std::cout << "Empty\n";
      } else {
        std::cout << slots[i].name << "\n";
      }
    }
    // Navigation
    std::cout << "Choose an option: \n";
    std::cout << "1) Use Item\n2) Discard Item\n3) Close Inventory\n";
    std::cout << "Answer: ";
    std::cin >> answer_inv;
    if (answer_inv == 1) {
      return use_display(); // Use Item 
    } else if (answer_inv == 2) {
      discard_item(); // Discard Item
      return 0;
    } else if ( answer_inv == 3) {
      return 0; // Close Inventory 
    } else {
      std::cout << "Invalid input\n";
      return 0;
    }
  }
  // USE ITEM METHOD (Display only - no item logic) 
  int use_display() {
    // Variables 
    int use_choice;
    // -- 
    std::cout << "Select an item (slot) to use: ";
    std::cin >> use_choice;
    // Check for invalid or empty
    if (use_choice < 1 || static_cast<std::size_t>(use_choice) > slots.size()) {
      std::cout << "Invalid slot.\n";
      return 0;
    }
    if (slots[use_choice - 1].name.empty()) {
      std::cout << "That slot is empty.\n";
      return 0;
    }
    return use_choice;
  }
  // Item look up function 
  const Item* get_item(int slot) const {
    if (slot < 1 || static_cast<std::size_t>(slot) > slots.size()) {
      return nullptr;
    }
    return &slots[slot - 1];
  }
  // DISCARD ITEM METHOD
  void discard_item() {
    // Variables 
    int discard_choice;
    // -- 
    std::cout << "Select an item to discard: ";
    std::cin >> discard_choice;
    // Check for invalid or empty
    if (discard_choice < 1 || static_cast<std::size_t>(discard_choice) > slots.size()) {
      std::cout << "Invalid slot.\n";
      return;
    }
    if (slots[discard_choice - 1].name.empty()) {
      std::cout << "That slot is already empty.\n";
      return;
    }
    // Actually discard 
    std::cout << "Discarded: " << slots[discard_choice - 1].name << ".\n";
    slots[discard_choice - 1] = Item{};
  }
  // SLOT UPGRADE METHOD 
  void add_slots(std::size_t count) {
    slots.resize(slots.size() + count); // count is the number that is chosen by player class 
  }
  // ADD LOOT METHOD
  bool add_loot(const Item& item) {
    // Use the first empty slot 
    for (std::size_t i = 0; i < slots.size(); i++) {
      if (slots[i].name.empty()) {
        slots[i] = item;
        std::cout << "Added " << item.name << " to inventory slot " << i+1 << ".\n";
        return true;
      }
    }
    // If there are no empty slots
    std::cout << "Inventory full! Choose a slot to replace, or 0 to skip:\n";
    for (std::size_t i = 0; i < slots.size(); i++) {
      std::cout << i+1 << ") " << slots[i].name << "\n";
    }
    int choice ;
    std::cout << "Choice: ";
    std::cin >> choice;
    if (choice == 0) {
      std::cout << "Loot abandoned.\n";
      return false;
    }
    if (choice < 1 || static_cast<std::size_t>(choice) > slots.size()) {
      std::cout << "Invalid slot. Loot abandoned.\n";
      return false;
    }
    std::cout << "Replaced " << slots[choice - 1].name << " with " << item.name << ".\n";
    slots[choice - 1] = item;
    return true;
  } 
  // REMOVE ITEM METHOD 
  void remove_item(int slot) {
    if (slot < 1 || static_cast<std::size_t>(slot) > slots.size()) {
      return;
    }
    slots[slot - 1] = Item{};
  }
};

// PLAYER --
class Player {
private: 
  Inventory inventory; // Inventory object
public: 
  bool inCombat = false;
  bool game_over = false;
  // Base Stats 
  int health = 50;
  int attack = 5;
  int attack_bonus = 0;
  int crit_attack = 7;
  int defense = 2;
  int defense_bonus = 0;
  int level = 1;
  // Game Progression Stats Tracking (Base)
  int movement = 0; // Moving throughout rooms 
  int enemies_encountered = 0;
  int enemies_killed = 0;
  int damage_taken = 0;
  int items_found = 0; // Loot found 
  // --  
  // CHECK INVENTORY METHOD
  void check_inventory(const Enemy* current_enemy = nullptr) {
    int slot = inventory.display_inventory(); // if player chooses use item, return slot value is stored otherwise just display is called
    if (slot != 0) {
      use_item(slot, current_enemy);
    } 
  }
  // USE ITEM METHOD 
  void use_item(int slot, const Enemy* current_enemy = nullptr) {
    // Check whether look up successful
    const Item* item = inventory.get_item(slot);
    if (item == nullptr) {
      return;
    }
    // Check in combat or not
    if (!inCombat && item->use_rule == UseRule::Combat) {
      std::cout << "You can only use healing items outside combat.\n";
      return;
    }
    // Apply the item's effects
    if (item->type == ItemType::Healing) {
      health += item->amount;
      std::cout << "You healed for " << item->amount << ".\n";
    } else if (item->type == ItemType::Attack) { // Attack items 
      attack_bonus += item->amount;
      std::cout << "Your next attack gets a + " << attack_bonus << " bonus.\n";
    } else if (item->type == ItemType::Defense) { // Defense items 
      defense_bonus += item->amount;
      std::cout << "You will take " << defense_bonus << " less attack damage next turn.\n";
    } else if (item->type == ItemType::Escape) { // Escape items
      if (current_enemy == nullptr) { // Extra check
        std::cout << "You can only use this item in combat.\n"; 
        return;
      }
      int escape_chance = 0;
      if (current_enemy->type != CombatType::Normal) {
        escape_chance = 0; // Bosses cannot escape 
        std::cout << "You cannot escape from here.\n";
      } else {
        escape_chance = current_enemy->Pitem_escape_chance;
      }
      if (chance(escape_chance)) {
        std::cout << "You escaped!\n";
        inCombat = false;
      } else {
        std::cout << "The escape item failed...\n";
      }
    }
    // Remove the item after use 
    inventory.remove_item(slot);
  }
  // LEVEL UP METHOD 
  void level_up(CombatType defeated_boss) {
    level++;
    // MINI BOSS 1
    if (defeated_boss == CombatType::MiniBoss1) {
      health = 100;
      attack = 10;
      crit_attack = 15;
      defense = 5;
      inventory.add_slots(3); // Call the add slots method from Inventory class using inventory object 
    } 
    // MINI BOSS 2
    if (defeated_boss == CombatType::MiniBoss2) {
      health = 150;
      attack = 15;
      crit_attack = 20;
      defense = 10;
      inventory.add_slots(5); // 10 slots 
    }
    // MAIN BOSS 
    if (defeated_boss == CombatType::MainBoss) {
      health = 200;
      attack = 20;
      crit_attack = 30;
      defense = 20;
      // inventory stays at 10
    }
  }
  // ADD ITEM WRAPPER METHOD (so can be accessed from combat)
  void add_loot(const Item& item) {
    inventory.add_loot(item);
  }
  void check_stats() {
    std::cout << "Current Stats:\n";
    std::cout << "Steps Taken: " << movement << "\n";
    std::cout << "Enemies Encountered: " << enemies_encountered << "\n";
    std::cout << "Enemies Killed: " << enemies_killed << "\n";
    std::cout << "Damage Taken: " << damage_taken << "\n";
    std::cout << "Items Found: " << items_found << "\n"; 
  }
};

// COMBAT --
class Combat {
private: 
  int combat_answer;
  bool isShielding = false;
  Enemy enemy; // Current enemy only (make object instance)
public: 
  int round_count = 1;
  // -- 
  // Using the chosen enemy from nav, copy it into this combat's enemy object
  Combat(const Enemy& starting_enemy) : enemy(starting_enemy) {}
  // COMBAT OPTIONS METHOD
  void combat_options(Player& player) {
    std::cout << "Round: " << round_count << ".\n";
    std::cout << "Current HP: " << player.health << ".\n";
    std::cout << "Current " << enemy.name << " HP: " << enemy.health << ".\n";
    std::cout << "1) Attack\n 2) Shield\n 3) Check Inventory\n 4) Escape\n";
    std::cout << "Answer: ";
    std::cin >> combat_answer;
    // Options 
    if (combat_answer == 1) {
      attack(player); // Attack
    } else if (combat_answer == 2) {
      shield(); // Shield
    } else if (combat_answer == 3) {
      player.check_inventory(&enemy); // Check Inventory
    } else if (combat_answer == 4) {
      escape(player); // Escape 
    } else {
      std::cout << "Invalid input.";
    }
  }
  // TURN ALTERNATE METHOD 
  void run(Player& player) {
    player.enemies_encountered++; // Stats
    player.inCombat = true; 
    // Ambush check for normal enemies
    if (enemy.type == CombatType::Normal && chance(enemy.ambush_chance)) {
      std::cout << enemy.name << " ambushed!\n";
      std::cout << "\nEnemy ambush turn\n";
      enemy_turn(player);
      if (player.health <= 0) {
        std::cout << "Game Over.\n";
        player.inCombat = false;
        return;
      }
    }
    while (player.health > 0 && enemy.health > 0 && player.inCombat) {
      std::cout << "\nPlayer turn: " << round_count << "\n";
      combat_options(player);
      // If the player dead or defeated the enemy, skip enemy's turn
      if (player.health <= 0) { // If player defeated 
        std::cout << "Game Over.";
        player.game_over = true;
        break;
      } else if (enemy.health <= 0) { // If enemy defeated 
        enemy_defeated(player);
        break;
      } else if (!player.inCombat) {
        break; // player escaped 
      }
      std::cout << "\nEnemy turn\n";
      enemy_turn(player); 
      // Only advance if the player is not defeated 
      if (player.health <= 0) {
        std::cout << "Game Over.";
        player.game_over = true;
        break;
      }
      round_count++;
    }
    player.inCombat = false;
    // Start secret boss immediately after wospo
    if (enemy.type == CombatType::MainBoss && enemy.health <= 0 && player.enemies_killed >= 100 && !player.game_over) {
      std::cout << "The path to the secret boss opens!\n";
      const Enemy* secret_boss = get_enemy(Encounter::SecretBoss);
      if (secret_boss != nullptr) {
        Combat secret_combat(*secret_boss);
        secret_combat.run(player);
      }
    }
  }
  // ATTACK METHOD
  void attack(Player& player) {
    if (chance(enemy.dodge_chance)) {
      std::cout << enemy.name << " dodged your attack!\n";
      return; // Stop, no damage is dealt
    }
    bool critical = chance(enemy.Pcrit_chance);
    int attack_damage = critical ? player.crit_attack : player.attack;
    attack_damage += player.attack_bonus; // Keep any item bonus 
    enemy.health -= attack_damage;
    if (critical) {
      std::cout << "Critical hit! You hit " << enemy.name << " for " << attack_damage << " damage.\n";  
    } else {
      std::cout << "You hit " << enemy.name << " for " << attack_damage << " damage.\n";
    }
    player.attack_bonus = 0; // Used on successful hit
  }
  // SHIELD METHOD
  void shield() {
    isShielding = true;
    std::cout << "You raised your shield, you will take less damage.\n";
  }
  // ESCAPE METHOD
  void escape(Player& player) {
    if (chance(enemy.Pescape_chance)) {
      std::cout << "You managed to escape!\n";
      player.inCombat = false; // End combat
    } else {
      std::cout << "You did not manage to escape\n";
    }
  } 
  // ENEMY'S OPTIONS METHOD
  void enemy_turn(Player& player) {
    // Roll for crtical hit and choose enemies damage 
    bool critical = chance(enemy.crit_chance);
    int enemy_damage = critical ? enemy.crit_attack : enemy.attack;
    // Shielding and defense bonus reduce damage 
    int damage_reduction = player.defense_bonus;
    if (isShielding) {
      damage_reduction += player.defense;
    }
    enemy_damage -= damage_reduction;
    if (enemy_damage < 0) {
      enemy_damage = 0;
    }
    player.health -= enemy_damage;
    player.damage_taken += enemy_damage;
    if (critical) {
      std::cout << enemy.name << " landed a critical hit!\n";
    }
    std::cout << enemy.name << " attacked for " << enemy_damage << " damage.\n";
    // Reset temporary defenses 
    player.defense_bonus = 0;
    isShielding = false;
  }
  // ENEMY DEFEATED METHOD (loot drops and progression)
  void enemy_defeated(Player& player) {
    player.enemies_killed++; // Stats
    if (enemy.type == CombatType::Normal) { // Loot drops for normal enemies only
      const LootTable* table = get_loot_table(enemy.random_encounter); // Check for loot table
      if (table == nullptr) {
        std::cout << "No loot table found\n";
        return;
      }
      if (!chance(table->drop_chance)) { // If chance is not equal to the drop chance
        std::cout << "No loot dropped.\n";
        return;
      }
      std::size_t item_index = chance(table->rare_chance) ? table->rare_item : table->common_item;
      const Item& item = item_catalog[item_index];
      std::cout << enemy.name << " dropped: " << item.name << "\n";
      player.items_found++; // Stats
      player.add_loot(item);
      return;
    } else if (enemy.type == CombatType::MiniBoss1) {
      std::cout << "You have received a door key!\n";
      player.level_up(enemy.type);
    } else if (enemy.type == CombatType::MiniBoss2) {
      std::cout << "You have received a door key!\n";
      player.level_up(enemy.type);
    } else if (enemy.type == CombatType::MainBoss) {
      std::cout << "You have defeated the main boss!\n";
      player.level_up(enemy.type);
      if (player.enemies_killed >= 100) {
        std::cout << "The path to the secret boss has opened!\n";
      } else {
        std::cout << "You have not defeated 100 enemies, the adventure ends here.\n";
        player.game_over = true;
      }
    } else if (enemy.type == CombatType::SecretBoss) {
      std::cout << "You have defeated the secret boss!\n";
      player.game_over = true;
    }
  }
};

// NAVIGATION --
class Navigation {
private: 
  bool starting_room = true; 
public: 
  int current_room = 1;
  // -- 
  // MAIN NAVIGATION METHOD
  void navigation_input(Player& player) {
    int answer_nav;
    std::cout << "ROOM: " << current_room << "\n" << "What would you like to do?\n";
    std::cout << "1) Pace Room\n" << "2) Enter Next Room\n" << (starting_room ? "" : "3) Enter Previous Room\n") << (starting_room ? "3) Check Inventory\n" : "4) Check Inventory\n") << (starting_room ? "4) Check Stats\n" : "5) Check Stats\n");
    std::cout << "Answer (Type corresponding number): ";
    std::cin >> answer_nav;
    if (answer_nav == 1) {
      Encounter encounter = pace(player); // Pace Room 
      if (encounter != Encounter::None) {
        const Enemy* found = get_enemy(encounter);
        if (found != nullptr) {
          Combat combat(*found); // Make Combat object using found enemy
          combat.run(player); // Start the loop 
        }
      }
    } else if (answer_nav == 2) {
      Encounter encounter = next_room(player); // Next Room
      if (encounter != Encounter::None) {
        const Enemy* found = get_enemy(encounter);
        if (found != nullptr) {
          Combat combat(*found);
          combat.run(player);
        }
      }
    } else if (answer_nav == 3) {
      // Enter Previous or Check Inventory
      if (!starting_room) {
        previous_room(player); // Previous Room 
      } else {
        player.check_inventory(); // Check Inventory   
      } 
    } else if (answer_nav == 4) {
      // Check Inventory or Check Stats
      if (!starting_room) {
        player.check_inventory(); // Check Inventory
      } else {
        player.check_stats(); // Check Stats
      }
    } else if (answer_nav == 5) {
      // Check Stats 
      if (!starting_room) {
        player.check_stats(); // Check Stats
      } else {
        std::cout << "Invalid input\n";
      }
    } else {
      std::cout << "Invalid input\n";
    }
  }
  // PACE ROOM METHOD
  Encounter pace(Player& player) {
    player.movement++; // Stats
    int result = rollPercent();
    // Rooms: 1, 2 and 3
    if (current_room >= 1 && current_room <= 3) {
      if (result <= 80) { // 80% Slime (1-80)
        std::cout << "A slime appeared!\n";
        return Encounter::Slime;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return Encounter::None;
      }
    // Rooms: 4, 5 and 6 
    } else if (current_room >= 4 && current_room <= 6) {
      if (result <= 50) { // 50% Slime (1-50)
        std::cout << "A slime appeared!\n";
        return Encounter::Slime;
      } else if (result <= 80) { // 30% Zombie (51-80) 
        std::cout << "A zombie appeared!\n";
        return Encounter::Zombie;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return Encounter::None;
      }
    // Rooms: 7, 8, 9 and 10
    } else if (current_room >= 7 && current_room <= 10) {
      if (result <= 40) { // 40% Slime (1-40)
        std::cout << "A slime appeared!\n";
        return Encounter::Slime;
      } else if (result <= 70) { // 30% Zombie (41-70) 
        std::cout << "A zombie appeared!\n";
        return Encounter::Zombie;
      } else if (result <= 80) { // 10% Wisp (71-80)
        std::cout << "A wisp appeared!\n";
        return Encounter::Wisp;
      } else { // 20% Nothing (81-100)
        std::cout << "Nothing appeared.\n";
        return Encounter::None;
      }
    } else {
      return Encounter::None;
    }
  }
  // NEXT ROOM METHOD
  Encounter next_room(Player& player) {
    Encounter boss = Encounter::None;
    if (current_room == 3 || current_room == 6 || current_room == 10) { // Bosses only happen once
      std::cout << "You hear an ominous sound beyond the door\n";
      std::cout << "Are you sure you'd like to proceed?\n";
      std::cout << "Answer (1 for yes, 0 for no): ";
      int answer_boss;
      std::cin >> answer_boss;
      if (answer_boss == 1) {
        if (current_room == 3) {
          // MUTATED SLIME 
          boss = Encounter::MutatedSlime;
        } else if (current_room == 6) {
          // ZOMBIE SOLDIER
          boss = Encounter::ZombieSoldier;
        } else if (current_room == 10) {
          // WOSPO
          boss = Encounter::Wospo;
        }
      } else if (answer_boss == 0) {
        return Encounter::None; // Stay in the room 
      } else {
        std::cout << "Invalid input\n"; 
        return Encounter::None; // Stay in the room 
      }
    }
    current_room++;
    player.movement++; // Stats
    starting_room_check();
    return boss;
  }
  // PREVIOUS ROOM METHOD
  int previous_room(Player& player) {
    current_room --;
    player.movement++; // Stats
    starting_room_check();
    return current_room;
  }
  // STARTING ROOM CHECK METHOD 
  void starting_room_check() {
    if (current_room == 1 || current_room == 4 || current_room == 7) {
      starting_room = true;
    } else {
      starting_room = false;
    }
  }
};

int main() {
  // Game Loop
  Player player;
  Navigation navigation;
  while (player.health > 0 && !player.game_over) {
    navigation.navigation_input(player);
  }
  if (player.health <= 0) {
    std::cout << "Game Over.\n";
  }
  return 0;
}
