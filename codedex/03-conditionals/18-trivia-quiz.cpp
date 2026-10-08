#include <iostream> 

int main() {
  int answer1;
  int answer2;
  std::string answer3;
  std::string answer4;
  int answer5;
  int score = 0;

  std::cout << "💧 What is the name of the world's longest river?\n";
  std::cout << "1) Missouri River\n" << "2) Nile\n" << "3) Amazon River\n" << "4) Yangtze River\n";
  std::cout << "Answer: ";
  std::cin >> answer1;

  if (answer1 == 2) {
    score++; // increase score for correct answer
  }

  std::cout << " \n";
  std::cout << "🦴 How many bones are in the human body?\n";
  std::cout << "1) 92\n" << "2) 150\n" << "3) 206\n" << "4) 10\n";
  std::cout << "Answer: ";
  std::cin >> answer2;

  if (answer2 == 3) {
    score++;
  }

  std::cout << " \n";
  std::cout << "😷 What food never spoils?\n";
  std::cout << "Type your answer: ";
  std::cin >> answer3;

  if (answer3 == "Honey" || "Salt" || "Sugar" || "White Rice" || "White Vinegar" || "Cornstarch" || "Baking Soda") {
    score++;
  }

  std::cout << " \n";
  std::cout << "🌱 What is the name of the tallest grass on earth?\n";
  std::cout << "Type your answer: ";
  std::cin >> answer4;

  if (answer4 == "Bamboo") {
    score++;
  }

  std::cout << " \n";
  std::cout << "🎲 How many dots are on a pair of dice?\n";
  std::cout << "Type your answer: ";
  std::cin >> answer5;

  if (answer5 == 42) {
    score++;
  }

  std::cout << score;
}
