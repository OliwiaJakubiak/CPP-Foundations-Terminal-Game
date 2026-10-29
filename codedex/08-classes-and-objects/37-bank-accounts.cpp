#include <iostream> 
#include <string>

// Define class
class BankAccount {
  public:  
  std::string name;
  int account_id;
  std::string account_type;
  double balance;
  // Methods
  double deposit(double deposited_amount) {
    balance += deposited_amount;
    return balance;
  }
  double withdraw(double withdrawn_amount) {
    balance -= withdrawn_amount;
    return balance;
  }
  void display_balance() {
    std::cout << "\nYour current balance is: " << balance << "\n";
  }
};

int main() {
  // Variables 
  bool bank_running = true;
  int navigation = 0;
  double amount = 0.0; // This holds user input to pass to the methods
  // Object 
  BankAccount user;
  // Attributes
  user.name = "User";
  user.account_id = 1234;
  user.account_type = "Savings";
  user.balance = 100.02;
  // Details
  std::cout << "Your details:\n";
  std::cout << "Name: " << user.name << "\n";
  std::cout << "Account ID: " << user.account_id << "\n";
  std::cout << "Account Type: " << user.account_type << "\n";
  // Navigation 
  while (bank_running) {
    std::cout << "What would you like to do?\n";
    std::cout << "1) Deposit\n" << "2) Withdraw\n" << "3) Check Balance\n";
    std::cout << "Answer: ";
    std::cin >> navigation;
    // Options 
    if (navigation == 1) {
      std::cout << "How much would you like to deposit?\n";
      std::cout << "Amount: ";
      std::cin >> amount;
      // Pass and call to method 
      double new_balance = user.deposit(amount); // Pass amount to the method
      std::cout << "Your new balance is: " << new_balance << "\n";
    }
    else if (navigation == 2) {
      std::cout << "How much would you like to withdraw?\n";
      std::cout << "Amount: ";
      std::cin >> amount;
      // Pass and call to method 
      double new_balance = user.withdraw(amount);
      std::cout << "Your new balance is: " << new_balance << "\n";
    }
    else if (navigation == 3) {
      user.display_balance();
    }
    else {
      std::cout << "Invalid\n";
      bank_running = false;
    }
  }
}
