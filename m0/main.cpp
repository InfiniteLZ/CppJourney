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

int main() {
    Item apple{"apple", 5};
    Item potion{"potion", 5};
    std::cout << apple.name + " " << apple.count << "\n";
    std::cout << potion.name + " " << potion.count << "\n";
    return 0;
};
