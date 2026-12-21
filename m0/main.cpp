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
    Item() : name("default"), count(0) {}
    Item(std::string itemName, int itemCount) : name(std::move(itemName)), count(itemCount) {}

    std::string name;
    int count;
};

// Turns a single line into a vector of individual words, quoted text counts as one word
std::vector<std::string> parseCommand(const std::string &s) {
    std::string holderString = "";
    std::vector<std::string> command;
    bool seenQuotes = false;
    bool justClosedQuotes = false;

    for (char ch : s) {
        // Kicks back text stuck to the end of a quote, like "sword"shield
        if (justClosedQuotes and ch != ' ') {
            std::cout << "error: text after a closing quote is not valid\n";
            return {};
        }
        justClosedQuotes = false;

        // Handles any strings with quotes, so the spaces inside stay part of the word
        if (ch == '"' or seenQuotes == true) {

            // Kicks back text stuck to the front of a quote, like long"sword"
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

            // Only saves real text, so extra spaces don't turn into empty words
            if (holderString.empty() == false) {
                command.push_back(holderString);
            }
            holderString = "";
            continue;
        }
        holderString += ch;
    }

    // Line is done, so kick back a missing end quote or save the last word
    if (seenQuotes) {
        std::cout << "error: missing closing quote\n";
        return {};
    }
    if (holderString.empty() == false) {
        command.push_back(holderString);
    }

    return command;
}

// Finds where an item is in the inventory, nullopt means it isn't there
std::optional<std::size_t> findItemIndex(const std::vector<Item> &v, const std::string &s) {
    for (std::size_t i = 0; i < v.size(); i++) {
        if (v[i].name == s) {
            return i;
        }
    }
    return std::nullopt;
}

// Turns text into an amount, or prints what is wrong with it and returns nullopt
std::optional<int> parseAmount(const std::string &text) {

    // stoi throws on bad text, so catch it here or the program crashes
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

    // stoi stops at the first bad character, so without this 3abc would count as 3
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

// Adds a new item, or adds to the count if it already exists
void addCommand(const std::vector<std::string> &command, std::vector<Item> &inventory) {
    if (command.size() != 3) {
        std::cout << "error: usage: add <name> <amount>\n";
        return;
    }

    std::optional<int> count = parseAmount(command[2]);
    if (!count) {
        return;
    }

    // If all looks good, add the item or update the item count
    const std::string &name = command[1];
    const std::optional<std::size_t> index = findItemIndex(inventory, name);

    if (!index) {
        inventory.emplace_back(name, *count);
        std::cout << "added " << *count << ' ' << name << " (now " << *count << ")\n";
        return;
    }

    // Subtract from the max instead of adding first, since adding is what would overflow
    if (*count > std::numeric_limits<int>::max() - inventory[*index].count) {
        std::cout << "error: total would be too large\n";
        return;
    }
    inventory[*index].count += *count;
    std::cout << "added " << *count << ' ' << name << " (now " << inventory[*index].count << ")\n";
}

// Takes away from an item, everything is checked first so a bad command changes nothing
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

    // Print before erasing, since the index won't point at this item after
    std::cout << "removed " << *count << ' ' << name << " (now " << inventory[*index].count
              << ")\n";

    // Gets rid of empty items so show never prints a 0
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

// Keeps taking commands until quit or Ctrl+D
void mainLoop() {
    std::vector<Item> inventory;

    while (true) {
        std::cout << '>';

        // ws skips blank lines, and getline fails on Ctrl+D so we can exit
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cout << '\n';
            break;
        }
        std::vector<std::string> parsedCommand = parseCommand(input);

        // Empty means the parser had nothing to run, so just ask again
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
