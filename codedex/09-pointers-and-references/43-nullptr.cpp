#include <iostream>
#include <string>

void reviewAction(const std::string& name, const std::string* extraComment) {
    if (extraComment != nullptr) {
      std::cout << "Thanks for the review, " << name << "! The team will get back to you if you had any questions.\n";
    } else {
      std::cout << "Thanks for the review, " << name << "!\n";
    }
  }

int main() {
  std::string user = "Brian";
  std::string comment = "It was great";

  reviewAction(user, nullptr); // Output else 
  reviewAction(user, &comment); // Output if
}
