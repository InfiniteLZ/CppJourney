#include <cstddef>
#include <exception>
#include <iostream>
#include <istream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Item {
    // constructors
    Item() : name("default"), count(0) {}
    Item(std::string itemName, int itemCount) : name(std::move(itemName)), count(itemCount) {}

    // Data
    std::string name;
    int count;
};

// Turns a single line into a vector of individual words
std::vector<std::string> parseCommand(const std::string &s) {
    std::string holderString = "";
    std::vector<std::string> command;
    bool seenQuotes = false;
    bool justClosedQuotes = false;

    for (char ch : s) {
        // Only a space can follow a closing quote
        if (justClosedQuotes and ch != ' ') {
            std::cout << "error: text after a closing quote is not valid\n";
            return {};
        }
        justClosedQuotes = false;

        // Handles any strings with quotes
        if (ch == '"' or seenQuotes == true) {

            // Handles strings with text outside the quotes
            if (holderString != "" and seenQuotes == false) {
                std::cout << "error: text before an opening quote is not valid\n";
                return {};
            }

            // Handles the rest of the quoted text
            if (ch == '"' and seenQuotes == true) {
                seenQuotes = false;
                justClosedQuotes = true;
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
        std::cout << "error: missing closing quote\n";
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
std::optional<int> parseAmount(const std::string &text) {

    // Attempts to convert the count argument to a number
    int count = 0;
    std::size_t charsProcessed = 0;
    try {
        count = std::stoi(text, &charsProcessed);
    } catch (std::invalid_argument &e) {
        std::cout << "error: amount is not a whole number\n";
        return std::nullopt;
    } catch (std::exception &e) {
        std::cout << "error: amount is out of range\n";
        return std::nullopt;
    }

    // Reject leftover characters, like the "abc" in "3abc"
    if (text.length() != charsProcessed) {
        std::cout << "error: amount is not a whole number\n";
        return std::nullopt;
    }
    if (count < 1) {
        std::cout << "error: amount must be at least 1\n";
        return std::nullopt;
    }
    return count;
}
// Add item to the inventory vector
void addCommand(const std::vector<std::string> &command, std::vector<Item> &inventory) {
    // Ensure there are the correct number of arguments for command
    if (command.size() != 3) {
        std::cout << "error: usage: add <name> <amount>\n";
        return;
    }

    std::optional<int> count = parseAmount(command[2]);
    if (!count) {
        return;
    }

    // if all looks good, add the item or update the item count
    const std::string &name = command[1];
    const std::optional<std::size_t> index = findItemIndex(inventory, name);

    if (!index) {
        inventory.emplace_back(name, *count);
        std::cout << "added " << *count << ' ' << name << " (now " << *count << ")\n";
        return;
    }

    // Check there is room before adding, so the total can't overflow an int
    if (*count > std::numeric_limits<int>::max() - inventory[*index].count) {
        std::cout << "error: total would be too large\n";
        return;
    }
    inventory[*index].count += *count;
    std::cout << "added " << *count << ' ' << name << " (now " << inventory[*index].count << ")\n";
}

void removeCommand(const std::vector<std::string> &command, std::vector<Item> &inventory) {
    if (command.size() != 3) {
        std::cout << "error: usage: remove <name> <amount>\n";
        return;
    }

    std::optional<int> count = parseAmount(command[2]);
    if (!count) {
        return;
    }

    const std::string &name = command[1];
    const std::optional<std::size_t> index = findItemIndex(inventory, name);

    if (!index) {
        std::cout << "error: no " << name << " in inventory\n";
        return;
    }

    if (inventory[*index].count < *count) {
        std::cout << "error: only " << inventory[*index].count << ' ' << name << ", can't remove "
                  << *count << '\n';
        return;
    }

    inventory[*index].count -= *count;

    // Print before erasing, because the index no longer points at this item afterwards
    std::cout << "removed " << *count << ' ' << name << " (now " << inventory[*index].count
              << ")\n";

    if (inventory[*index].count < 1) {
        inventory.erase(inventory.begin() + static_cast<std::ptrdiff_t>(*index));
    }
}

void showInventory(const std::vector<Item> &v) {
    if (v.empty()) {
        std::cout << "Inventory is empty\n";
    }
    for (const Item &item : v) {
        std::cout << item.name << ": " << item.count << '\n';
    }
}

void showHelp() {
    std::cout << "add <name> <amount>     add to an item, creating it if needed\n"
              << "remove <name> <amount>  take away from an item\n"
              << "show                    list every item and its count\n"
              << "help                    show this list\n"
              << "quit                    exit the program\n"
              << "Put quotes around names with spaces: add \"long sword\" 1\n";
}

void mainLoop() {
    std::vector<Item> inventory;

    while (true) {
        std::cout << '>'; // Prompt

        // Turn the string into a vector of commands
        std::string input;
        if (!std::getline(std::cin >> std::ws, input)) {
            break;
        }
        std::vector<std::string> parsedCommand = parseCommand(input);

        // Command block
        if (parsedCommand.empty()) {
            continue;
        } else if (parsedCommand[0] == "quit") {
            break;
        } else if (parsedCommand[0] == "add") {
            addCommand(parsedCommand, inventory);
        } else if (parsedCommand[0] == "remove") {
            removeCommand(parsedCommand, inventory);
        } else if (parsedCommand[0] == "show") {
            showInventory(inventory);
        } else if (parsedCommand[0] == "help") {
            showHelp();
        } else {
            std::cout << "error: unknown command '" << parsedCommand[0] << "' (try help)\n";
        }
    }
}

int main() {
    mainLoop();
    return 0;
}
