#include "Items.h"
#include <iostream>
#include <iomanip>
#include <sstream>

// ─────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────
static void printRow(const std::string& label, const std::string& value) {
    std::cout << "  " << std::left << std::setw(14) << label << ": " << value << "\n";
}

// ─────────────────────────────────────────────
//  Book
// ─────────────────────────────────────────────
Book::Book(int id, const std::string& title, const std::string& author,
           int year, const std::string& isbn, const std::string& genre, int pages)
    : LibraryItem(id, title, author, year), isbn(isbn), genre(genre), pages(pages) {}

void Book::display() const {
    std::cout << "[BOOK] ID:" << id << "\n";
    printRow("Title",  title);
    printRow("Author", creator);
    printRow("Year",   std::to_string(year));
    printRow("ISBN",   isbn);
    printRow("Genre",  genre);
    printRow("Pages",  std::to_string(pages));
    printRow("Status", available ? "Available" : "Borrowed");
}
std::string Book::getTypeString() const { return "BOOK"; }
ItemType Book::getType() const { return ItemType::BOOK; }
std::string Book::getIsbn() const { return isbn; }
std::string Book::getGenre() const { return genre; }
int Book::getPages() const { return pages; }

std::string Book::serialize() const {
    // Format: BOOK|id|title|creator|year|available|isbn|genre|pages
    std::ostringstream oss;
    oss << "BOOK|" << id << "|" << title << "|" << creator << "|" << year
        << "|" << available << "|" << isbn << "|" << genre << "|" << pages;
    return oss.str();
}

// ─────────────────────────────────────────────
//  Magazine
// ─────────────────────────────────────────────
Magazine::Magazine(int id, const std::string& title, const std::string& editor,
                   int year, int issueNumber, const std::string& category)
    : LibraryItem(id, title, editor, year), issueNumber(issueNumber), category(category) {}

void Magazine::display() const {
    std::cout << "[MAGAZINE] ID:" << id << "\n";
    printRow("Title",    title);
    printRow("Editor",   creator);
    printRow("Year",     std::to_string(year));
    printRow("Issue No", std::to_string(issueNumber));
    printRow("Category", category);
    printRow("Status",   available ? "Available" : "Borrowed");
}
std::string Magazine::getTypeString() const { return "MAGAZINE"; }
ItemType Magazine::getType() const { return ItemType::MAGAZINE; }
int Magazine::getIssueNumber() const { return issueNumber; }
std::string Magazine::getCategory() const { return category; }

std::string Magazine::serialize() const {
    std::ostringstream oss;
    oss << "MAGAZINE|" << id << "|" << title << "|" << creator << "|" << year
        << "|" << available << "|" << issueNumber << "|" << category;
    return oss.str();
}

// ─────────────────────────────────────────────
//  DVD
// ─────────────────────────────────────────────
DVD::DVD(int id, const std::string& title, const std::string& director,
         int year, int durationMins, const std::string& genre, const std::string& rating)
    : LibraryItem(id, title, director, year), durationMins(durationMins),
      genre(genre), rating(rating) {}

void DVD::display() const {
    std::cout << "[DVD] ID:" << id << "\n";
    printRow("Title",    title);
    printRow("Director", creator);
    printRow("Year",     std::to_string(year));
    printRow("Duration", std::to_string(durationMins) + " mins");
    printRow("Genre",    genre);
    printRow("Rating",   rating);
    printRow("Status",   available ? "Available" : "Borrowed");
}
std::string DVD::getTypeString() const { return "DVD"; }
ItemType DVD::getType() const { return ItemType::DVD; }
int DVD::getDuration() const { return durationMins; }
std::string DVD::getGenre() const { return genre; }
std::string DVD::getRating() const { return rating; }

std::string DVD::serialize() const {
    std::ostringstream oss;
    oss << "DVD|" << id << "|" << title << "|" << creator << "|" << year
        << "|" << available << "|" << durationMins << "|" << genre << "|" << rating;
    return oss.str();
}
