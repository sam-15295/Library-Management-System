#pragma once
#include "LibraryItem.h"

// ─────────────────────────────────────────────
//  Book
// ─────────────────────────────────────────────
class Book : public LibraryItem {
    std::string isbn;
    std::string genre;
    int pages;

public:
    Book(int id, const std::string& title, const std::string& author,
         int year, const std::string& isbn, const std::string& genre, int pages);

    void display() const override;
    std::string getTypeString() const override;
    ItemType getType() const override;
    std::string serialize() const override;

    std::string getIsbn() const;
    std::string getGenre() const;
    int getPages() const;
};

// ─────────────────────────────────────────────
//  Magazine
// ─────────────────────────────────────────────
class Magazine : public LibraryItem {
    int issueNumber;
    std::string category;

public:
    Magazine(int id, const std::string& title, const std::string& editor,
             int year, int issueNumber, const std::string& category);

    void display() const override;
    std::string getTypeString() const override;
    ItemType getType() const override;
    std::string serialize() const override;

    int getIssueNumber() const;
    std::string getCategory() const;
};

// ─────────────────────────────────────────────
//  DVD
// ─────────────────────────────────────────────
class DVD : public LibraryItem {
    int durationMins;
    std::string genre;
    std::string rating;   // e.g. "PG-13", "U/A"

public:
    DVD(int id, const std::string& title, const std::string& director,
        int year, int durationMins, const std::string& genre,
        const std::string& rating);

    void display() const override;
    std::string getTypeString() const override;
    ItemType getType() const override;
    std::string serialize() const override;

    int getDuration() const;
    std::string getGenre() const;
    std::string getRating() const;
};
