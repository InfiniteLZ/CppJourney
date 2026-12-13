#include <cstddef>
#include <iostream>
#include <istream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

struct Item {
    // constructors
    Item() : name("default"), count(0) {};
    Item(std::string itemName, int itemCount) : name(std::move(itemName)), count(itemCount) {};

    // Data
    std::string name;
    int count;
};

// Turns a single line into a vector of individual words
std::vector<std::string> parseCommand(const std::string &s) {
    std::string holderString = "";
    std::vector<std::string> command;
    bool seenQuotes = false;

    for (char ch : s) {
        // Handles any strings with quotes
        if (ch == '"' or seenQuotes == true) {

            // Handles strings with text outside the quotes
            if (holderString != "" and seenQuotes == false) {
                std::cout << "Text before opening strings are not valid.\n";
                return {};
            }

            // Handles the rest of the quoted text
            if (ch == '"' and seenQuotes == true) {
                seenQuotes = false;
            } else if (ch == '"' and seenQuotes == false) {
                seenQuotes = true;
            } else {
                holderString += ch;
            }
            continue;
        }

        // Handles spaces between text outside of quotes
        if (ch == ' ') {

            // Text ready to be commited is committed and holder string is reset
            if (holderString.empty() == false) {
                command.push_back(holderString);
            }
            holderString = "";
            continue;
        }
        holderString += ch;
    }

    // both of these handle missing end quotes and empty final strings
    if (seenQuotes) {
        std::cout << "Missing end quotes\n";
        return {};
    }
    if (holderString.empty() == false) {
        command.push_back(holderString);
    }

    return command;
}

// Find an item from a vector
std::optional<std::size_t> findItemIndex(const std::vector<Item> &v, std::string &s) {
    for (std::size_t i = 0; i < v.size(); i++) {
        if (v[i].name == s) {
            return i;
        }
    }
    return std::nullopt;
}

void addCommand(const std::vector<std::string> &command, std::vector<Item> item) {
    // Error checking block of code
    auto errorMessage = []() { std::cout << "Incorrect command. Use add <item> <count>\n"; };
    std::string itemName;
    int count;

    if (command.size() != 3) {
        errorMessage();
        return;
    }

    try {
        count = std::stoi(command[2]);
    } catch (std::exception &e) {
        std::cout << "Command block 3 is not a number!\n" << e.what();
    }
}

void mainLoop() {
    std::vector<Item> inventory;

    while (true) {
        std::cout << '>';
        std::vector<Item> inventory;
        std::string input;

        std::getline(std::cin >> std::ws, input);
        std::vector<std::string> parsedCommand = parseCommand(input);

        for (const auto &i : parsedCommand) {
            std::cout << i << '\n';
        }

        if (input == "quit") {
            break;
        } else {
            std::cout << "Invalid Command. Check your input, or type help.\n";
        }
    }
}

int main() {
    mainLoop();
    return 0;
};
