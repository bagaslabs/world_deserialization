#include "item_decoder.h"

#include <iostream>

int main() {
    try {
        const std::vector<Item> items = load_from_file("items.dat");

        std::cout << "Loaded " << items.size() << " items.\n";
        if (items.empty()) {
            return 0;
        }

        const Item& first_item = items.front();
        const Item& last_item = items.back();
        std::cout << "First item: " << first_item.id << " - " << first_item.name << '\n';
        std::cout << "Last item: " << last_item.id << " - " << last_item.name << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Failed to load items.dat: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
