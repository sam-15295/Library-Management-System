#include "LibraryItem.h"
#include <algorithm>
#include <cctype>

LibraryItem::LibraryItem(int id, const std::string& title,
                         const std::string& creator, int year)
    : id(id), title(title), creator(creator), year(year), available(true) {}

int LibraryItem::getId() const { return id; }
std::string LibraryItem::getTitle() const { return title; }
std::string LibraryItem::getCreator() const { return creator; }
int LibraryItem::getYear() const { return year; }
bool LibraryItem::isAvailable() const { return available; }
void LibraryItem::setAvailable(bool status) { available = status; }

bool LibraryItem::matchesQuery(const std::string& query) const {
    // Case-insensitive substring search across title and creator
    auto toLower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    };
    std::string q = toLower(query);
    return toLower(title).find(q) != std::string::npos ||
           toLower(creator).find(q) != std::string::npos;
}
