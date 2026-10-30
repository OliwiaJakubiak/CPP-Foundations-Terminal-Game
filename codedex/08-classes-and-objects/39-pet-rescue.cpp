#include <iostream> 
#include <string>

// Define class 
class Cat {
private:
  std::string name;
  std::string breed;
  int age;
  bool rescued;
  int mood;
  int hunger;
// Constructor
public: 
  Cat(std::string n, std::string b, int a, bool r, int m, int h) {
    name = n;
    breed = b;
    age = a;
    rescued = r;
    mood = m;
    hunger = h;
  }
  // Methods
  int feed() {
    hunger++;
    return hunger;
  } 
  int play() {
    mood++;
    return mood;
  }
  void status() {
    std::cout << "Pet's condition:\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Breed: " << breed << "\n";
    std::cout << "Age: " << age << "\n";
    std::cout << "Rescued: " << (rescued ? "Yes" : "No") << "\n";
    std::cout << "Mood: " << mood << "\n";
    std::cout << "Hunger: " << hunger << "\n";
  }
};
// Define fucntions 
void interaction(Cat& pet) {
  int choice;
  std::cout << "What would you like to do?\n";
  std::cout << "1) Feed pet\n" << "2) Play with pet\n" << "3) Check Status of pet\n";
  std::cout << "Choice: ";
  std::cin >> choice;
  if (choice == 1) {
    pet.feed();
  }
  else if (choice == 2) {
    pet.play();
  }
  else if (choice == 3) {
    pet.status();
  }
  else {
    std::cout << "Invalid\n";
  }
}

int main() {
  // Variables 
  bool rescue_running = true;
  int navigation = 0;
  // Run constructor 
  Cat garfield("Garfield", "Orange", 10, false, 0, 5);
  Cat hellokitty("Hello Kitty", "white", 2, false, 10, 3);
  // App
  while (rescue_running) {
    // Options
    std::cout << "What would you like to do?\n";
    std::cout << "1) View pets\n" << "2) Interact with pets\n";
    std::cout << "Choice: ";
    std::cin >> navigation;
    // Navigation options 
    if (navigation == 1) {
      std::cout << "Pets:\n";
      garfield.status();
      std::cout << "\n";
      hellokitty.status();
    }
    else if (navigation == 2) {
      std::cout << "Which pet would you like to interact with?\n";
      std::cout << "1) Garfield\n" << "2) Hello Kitty\n";
      std::cout << "Choice: ";
      std::cin >> navigation;
      if (navigation == 1) {
        interaction(garfield);
      }
      else if (navigation == 2) {
        interaction(hellokitty);
      }
      else {
        std::cout << "Invalid\n";
        rescue_running = false;
      }
    }
  }
}
