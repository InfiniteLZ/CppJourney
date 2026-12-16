// TODO:
// 1) work on making the parser work with istringstream and getlines

#include <cstddef>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Item {
    Item(std::string Name, int Amount) : name(std::move(Name)), amount(Amount) {};

    std::string name;
    int amount;
};

void genericError() {
    std::cout << "Error: Invalid syntax. Use [help] to view how to use this command.\n";
    return;
}

// Requires the function to have the argument std::cin for this to work
// splits input stream by spaces into a vector
std::vector<std::string> parseCommand(std::string &command) {

    std::vector<std::string> commands;
    if (command == "") {
        genericError();
        return {};
    }
    std::istringstream iss(command);
    std::string word;

    while (iss >> std::ws >> word) {
        commands.push_back(word);
    }
    return commands;
}

// Make sure that command is in the following format:
// [command 1]: add [command 2]: Item name [command 3]: Item Count.
void addItem(const std::vector<std::string> &Command) {

    if (Command.size() != 3) {
        genericError();
    }

    try {
        size_t amount = std::stoi(Command[2]);

        if (amount != Command[2].size()) {
            genericError();
        }
    } catch (std::exception &e) {
        genericError();
    }
}

void mainLoop() {
    std::string input;
    std::getline(std::cin >> std::ws, input);
    std::vector<std::string> command = parseCommand(input);
    std::cout << command.size() << '\n';

    if (command.size() < 1) {
        genericError();
    }
    for (const std::string &text : command) {
        std::cout << text << '\n';
    }
}
int main() {
    while (true) {
        mainLoop();
    }
    return 0;
}
