#pragma once

#include <cstddef>
#include <iosfwd>
#include <map>
#include <string>

class GroceryTracker {
public:
    bool LoadPurchases(std::istream& purchases);
    std::size_t GetFrequency(const std::string& item) const;
    void PrintFrequencies(std::ostream& output) const;
    void PrintHistogram(std::ostream& output) const;

private:
    struct ItemCount {
        std::string displayName;
        std::size_t count = 0;
    };

    static std::string Normalize(std::string item);

    // Store one record per item. The normalized keys keep reports alphabetical.
    std::map<std::string, ItemCount> items;
};
