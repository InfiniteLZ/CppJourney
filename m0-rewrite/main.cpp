// TODO:
// 1) work on making the parser work with istringstream and getlines

#include <cstddef>
#include <cstdlib>
#include <cstdint>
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
enum Errors : uint8_t{
    GENERIC,
    EXIT_FAIL,
    EXITING,
};

void showError(Errors error){
    switch (error){
        case Errors::GENERIC:
            std::cout << "ERROR: Use <help> to view commands.\n";
            return;
        case Errors::EXIT_FAIL:
            std::cout << "ERROR: Use <quit> to exit program, or use <help> to view commands.\n";
            return;
        case Errors::EXITING:
            std::cout << "ERROR: EoF detected, Exiting\n";
            return;
    }

    std::cout << "ERROR: No error given for this statement.\n";
    return;
}


// Requires the function to have the argument std::cin for this to work
// splits input stream by spaces into a vector
// This function assumes that std::ws was entered before being parsed
std::vector<std::string> parseCommand(std::string &command) {

    int maxCommandSize = 3;
    std::vector<std::string> commands;
    commands.reserve(maxCommandSize);
    
    std::istringstream iss(command);
    std::string word;

    while (iss >> word) {
        commands.emplace_back(word);
    }
    return commands;
}

// Make sure that command is in the following format:
// [command 1]: add [command 2]: Item name [command 3]: Item Count.
void addItem(const std::vector<std::string> &Command) {

    if (Command.size() != 3) {
        showError(Errors::GENERIC);
    }

    try {
        size_t amount = std::stoi(Command[2]);

        if (amount != Command[2].size()) {
            showError(Errors::GENERIC);
        }
    } catch (std::exception &e) {
        showError(Errors::GENERIC);
    }

    
}

void mainLoop() {
    while (true) {
        std::string input;;
        if (!std::getline(std::cin, input)){
            showError(Errors::EXITING);
            break;        
        }
        if (input == "\n"){
            showError(Errors::GENERIC);
            continue;
        }
        std::vector<std::string> command = parseCommand(input);
        std::cout << command.size() << '\n';

        for (const std::string &text : command) {
            std::cout << text << '\n';
        }
    }
}

int main() {
    mainLoop();
    return 0;
}
