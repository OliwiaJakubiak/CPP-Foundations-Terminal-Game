# C++ Foundations & Terminal Game 

An archive of core C++ fundamentals, memory management exercises and a standalone terminal game built from scratch without external engines or libraries. 

I created this repository to reinforce my pure C++ foundations, covering object-oriented design and raw-pointers. 

---
## Featured Project: Terminal Dungeon Crawler (`codedex/final-project`)

What began as a mid-course checkpoint prototype evolved into a complete, expanded turn-based dungeon crawler for my final capstone project.

* **Premise:** Explore rooms, manage limited inventory slots and battle enemies alongside mini-bosses, a main boss and a hidden secret boss! 
* **Evolution from Prototype (`checkpoint-project` -> `final-project`):**
  * **Data-Driven Design:** Replaced 30+ loose variables and massive nested `ìf / else if` blocks in `main()` with `enum class` states, `struct` definitions (`Enemy`, `Item`, `LootTable`), and `const std::vector` lookup tables.
  * **Safe Pointer Lookups:** Implemented `nullptr`-safe helper functions (`get_enemy`, `get_loot_table`) returning `const` pointers rather than duplicating entity stats inline.
  * **Encapsulated Inventory System:** Built an `Inventory` class managing dynamic `std::vector<Item>` slots, slot upgrades, item replacement prompts and usage rules (`Combat` vs `Anytime`).
  * **Modern RNG & Combat Depth:** Upgraded from `std::rand()` to `std::mt19937` (`<random>`) for ambush, dodge, critical hit, escape and tiered loot drop rolls.

### How to Compile & Run
```bash
g++ -std=c++17 codedex/final-project/main.cpp -o game
./game
```
*(Note: Update `main.cpp` above to match your exact filename if different.)*

---

## Repository Structure 
* **`codedex/final-project/`** - The full, data-driven terminal RPG capstone.
* **`codedex/checkpoint-project/`** - The original procedural prototype built with basic loops and conditionals.
* **`codedex/`** - 40+ structured exercises covering core C++ syntax, data structures, OOP and pointers.

## Core C++ Topics Reinforced
* **Memory & Pointers (`40`-`45`):** Raw pointers, memory addresses (`&`), dereferencing (`*`), `nullptr` safety and `const` references. 
* **Object-Oriented Programming (`34`-`39`):** Class encapsulation, private helper methods, state management and `enum class` type safety. 
* **Data Structures & Control Flow (`01`-`33`):** `std::vector`, `std::size_t`, `<random>` (`std::mt19937`) and modular functions.

<details>
<summary><strong>View Full Exercise Index (45 Completed Exercises)</strong></summary>

| Module | Exercise | Status |
| :---- | :--- | :---: | 
| **Basics & Variables** | `01-the-program.cpp` (Hello World) | ✔ |
| **Basics & Variables** | `02-howdy.cpp` (Hello World) | ✔ |
| **Basics & Variables** | `03-see-ya-later-alligator.cpp` (Hello World) | ✔ |
| **Basics & Variables** | `04-ouija-board.cpp` (Hello World) | ✔ |
| **Basics & Variables** | `05-sign-bunny.cpp` (Hello World) | ✔ |
| **Basics & Variables** | `07-declaration-of-independence` (Variables) | ✔ |
| **Basics & Variables** | `08-ipo` (Variables) | ✔ |
| **Basics & Variables** | `09-temperature` (Variables) | ✔ |
| **Basics & Variables** | `10-knighthood` (Variables) | ✔ |
| **Basics & Variables** | `11-month-over-month` (Variables) | ✔ |
| **Basics & Variables** | `12-cat-years` (Variables) | ✔ |
| **Conditionals & Loops** | `14-fever` (Conditionals) | ✔ |
| **Conditionals & Loops** | `15-levels-and-ranks` (Conditionals) | ✔ |
| **Conditionals & Loops** | `16-fortune-cookie` (Conditionals) | ✔ |
| **Conditionals & Loops** | `17-voting` (Conditionals) | ✔ |
| **Conditionals & Loops** | `18-trivia-quiz` (Conditionals) | ✔ |
| **Conditionals & Loops** | `20-guess-the-number` (Loops) | ✔ |
| **Conditionals & Loops** | `21-counting-sheep` (Loops) | ✔ |
| **Conditionals & Loops** | `22-99-bottles` (Loops) | ✔ |
| **Conditionals & Loops** | `23-fizz-buzz` (Loops) | ✔ |
| **HALFWAY** | `checkpoint-project` | ✔ |
| **Vectors & Functions** | `24-surivival-gear` (Vectors) | ✔ |
| **Vectors & Functions** | `25-lemonade-stand` (Vectors) | ✔ |
| **Vectors & Functions** | `26-order-cart` (Vectors) | ✔ |
| **Vectors & Functions** | `27-roadtrip-playlist` (Vectors) | ✔ |
| **Vectors & Functions** | `28-sum-of-even-product-of-odd` (Vectors) | ✔ |
| **Vectors & Functions** | `30-food-menu` (Functions) | ✔ |
| **Vectors & Functions** | `31-ooo` (Functions) | ✔ |
| **Vectors & Functions** | `32-conversions` (Functions) | ✔ |
| **Vectors & Functions** | `33-tips-calculator` (Functions) | ✔ |
| **Classes & Objects** | `34-restaurants` (Classes & Objects) | ✔ |
| **Classes & Objects** | `35-peter-luger-steak-house` (Classes & Objects) | ✔ |
| **Classes & Objects** | `36-old-money-new-money` (Classes & Objects) | ✔ |
| **Classes & Objects** | `37-bank-accounts` (Classes & Objects) | ✔ |
| **Classes & Objects** | `38-classic-cars` (Classes & Objects) | ✔ |
| **Classes & Objects** | `39-pet-rescue` (Classes & Objects) | ✔ |
| **Pointers & References** | `40-memories` (Pointers & References) | ✔ |
| **Pointers & References** | `41-a-few-pointers` (Pointers & References) | ✔ |
| **Pointers & References** | `42-dereference` (Pointers & References) | ✔ |
| **Pointers & References** | `43-nullptr` (Pointers & References) | ✔ |
| **Pointers & References** | `44-celebrity-names` (Pointers & References) | ✔ |
| **Pointers & References** | `45-healing-potion` (Pointers & References) | ✔ |
| **CAPSTONE** | `final-project` | ✔ |

</details>

