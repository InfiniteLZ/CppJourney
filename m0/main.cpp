#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Item {
    Item(std::string itemName, int itemCount) : name(std::move(itemName)), count(itemCount) {};
    std::string name;
    int count;
};

struct Player {
    Player(std::string &pName) : name(pName) {};

    std::string name;
    std::vector<Item> inventory;
};

std::string promptUserInput(){
  std::string prompt = "> ";
  std::cout << prompt;

  std::string input;
  std::cin >> input;

  return input;
};

void mainMenu(){
  while (true) {
    std::string userInput = promptUserInput();

    if(userInput == "exit"){
      break;
    }
  }
};

int main() {
    mainMenu();
    return 0;
};
