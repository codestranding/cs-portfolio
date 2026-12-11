#include "GroceryTracker.h"

#include <algorithm>
#include <cctype>
#include <istream>
#include <ostream>

std::string GroceryTracker::Normalize(std::string item) {
    std::transform(item.begin(), item.end(), item.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                   });
    return item;
}

bool GroceryTracker::LoadPurchases(std::istream& purchases) {
    std::map<std::string, ItemCount> loadedItems;
    std::string item;

    // Count each purchase as it is read and keep the first spelling for display.
    while (purchases >> item) {
        const auto result = loadedItems.try_emplace(Normalize(item), ItemCount{item, 0});
        ++result.first->second.count;
    }

    // Keep the previous counts if reading failed before reaching the end.
    if (purchases.bad() || !purchases.eof()) {
        return false;
    }

    items.swap(loadedItems);
    return true;
}

std::size_t GroceryTracker::GetFrequency(const std::string& item) const {
    const auto match = items.find(Normalize(item));
    if (match == items.end()) {
        return 0;
    }
    return match->second.count;
}

void GroceryTracker::PrintFrequencies(std::ostream& output) const {
    for (const auto& entry : items) {
        const ItemCount& item = entry.second;
        output << item.displayName << ' ' << item.count << '\n';
    }
}

void GroceryTracker::PrintHistogram(std::ostream& output) const {
    for (const auto& entry : items) {
        const ItemCount& item = entry.second;
        output << item.displayName << ' ' << std::string(item.count, '*') << '\n';
    }
}
