#include <cstddef>
#include <exception>
#include <iostream>
#include <istream>
#include <optional>
#include <stdexcept>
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
std::optional<std::size_t> findItemIndex(const std::vector<Item> &v, const std::string &s) {
    for (std::size_t i = 0; i < v.size(); i++) {
        if (v[i].name == s) {
            return i;
        }
    }
    return std::nullopt;
}

// Add item to the inventory vector
void addCommand(const std::vector<std::string> &command, std::vector<Item> &item) {
    // Ensure there are the correct number of arguments for command
    if (command.size() != 3) {
        std::cout << "Invalid command. Use add <name> <amount>\n";
        return;
    }

    // Attempts to convert the count argument to a number
    int count = 0;
    std::size_t charsProcessed = 0;
    try {
        count = std::stoi(command[2], &charsProcessed);
    } catch (std::invalid_argument &e) {
        std::cout << "Amount is not a whole number\n";
        return;
    } catch (std::exception &e) {
        std::cout << "Problem converting the count\n";
    }

    // If the command does not have the correct argument count, or count is negative, kick it back
    if (command[2].length() != charsProcessed) {
        std::cout << "Invalid command. Use add <name> <amount>\n";
        return;
    }
    if (count < 1) {
        std::cout << "Amount must be a positive number\n";
        return;
    }

    // if all looks good, add the item or update the item count
    const std::string &name = command[1];
    const std::optional<std::size_t> index = findItemIndex(item, name);

    if (!index) {
        item.emplace_back(name, count);
    } else if (index) {
        item[*index].count += count;
    } else {
        std::cout << "Invalid command. Use add <name> <amount>\n";
    }
    return;
}

void showInventory(const std::vector<Item> &v) {
    if (v.empty()) {
        std::cout << "Inventory is empty\n";
    }
    for (const Item &item : v) {
        std::cout << item.name << '\t' << item.count << '\n';
    }
    return;
}

void mainLoop() {
    std::vector<Item> inventory;

    while (true) {
        std::cout << '>'; // Prompt

        // Turn the string into a vector of commands
        std::string input;
        if (!std::getline(std::cin >> std::ws, input)) {
            break;
        };
        std::vector<std::string> parsedCommand = parseCommand(input);

        // Command block
        if (parsedCommand.empty()) {
            continue;
        } else if (parsedCommand[0] == "quit") {
            break;
        } else if (parsedCommand[0] == "add") {
            addCommand(parsedCommand, inventory);
        } else if (parsedCommand[0] == "show") {
            showInventory(inventory);
        } else {
            std::cout << "No valid command given. use help to find correct usage.\n";
        }
    }
}

int main() {
    mainLoop();
    return 0;
};
