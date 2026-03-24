#pragma once
#include <string>

enum class ItemType { BOOK, MAGAZINE, DVD };

class LibraryItem {
protected:
    int id;
    std::string title;
    std::string creator;   // author / editor / director
    int year;
    bool available;

public:
    LibraryItem(int id, const std::string& title, const std::string& creator, int year);
    virtual ~LibraryItem() = default;

    // Pure virtual — every subclass must implement its own display & type info
    virtual void display() const = 0;
    virtual std::string getTypeString() const = 0;
    virtual ItemType getType() const = 0;
    virtual std::string serialize() const = 0;   // for file I/O

    // Getters
    int getId() const;
    std::string getTitle() const;
    std::string getCreator() const;
    int getYear() const;
    bool isAvailable() const;

    // Setters
    void setAvailable(bool status);

    // Search helper
    bool matchesQuery(const std::string& query) const;
};
