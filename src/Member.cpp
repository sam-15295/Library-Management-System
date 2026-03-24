#include "Member.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

Member::Member(int memberId, const std::string& name,
               const std::string& email, const std::string& phone)
    : memberId(memberId), name(name), email(email), phone(phone) {}

int Member::getMemberId() const { return memberId; }
std::string Member::getName() const { return name; }
std::string Member::getEmail() const { return email; }
const std::vector<int>& Member::getCurrentBorrows() const { return currentBorrows; }
const std::vector<BorrowRecord>& Member::getBorrowHistory() const { return borrowHistory; }

bool Member::hasBorrowed(int itemId) const {
    return std::find(currentBorrows.begin(), currentBorrows.end(), itemId)
           != currentBorrows.end();
}

bool Member::borrowItem(int itemId, const std::string& itemTitle, const std::string& date) {
    if ((int)currentBorrows.size() >= MAX_BORROWS) return false;
    currentBorrows.push_back(itemId);
    borrowHistory.push_back({itemId, itemTitle, date, ""});
    return true;
}

bool Member::returnItem(int itemId, const std::string& returnDate) {
    auto it = std::find(currentBorrows.begin(), currentBorrows.end(), itemId);
    if (it == currentBorrows.end()) return false;
    currentBorrows.erase(it);
    // Update most recent open record for this item
    for (auto rit = borrowHistory.rbegin(); rit != borrowHistory.rend(); ++rit) {
        if (rit->itemId == itemId && rit->returnDate.empty()) {
            rit->returnDate = returnDate;
            break;
        }
    }
    return true;
}

void Member::display() const {
    std::cout << "Member ID : " << memberId << "\n"
              << "Name      : " << name << "\n"
              << "Email     : " << email << "\n"
              << "Phone     : " << phone << "\n"
              << "Borrowed  : " << currentBorrows.size() << "/" << MAX_BORROWS << "\n";
    if (!currentBorrows.empty()) {
        std::cout << "Current borrows: ";
        for (int id : currentBorrows) std::cout << id << " ";
        std::cout << "\n";
    }
    if (!borrowHistory.empty()) {
        std::cout << "Borrow history:\n";
        for (const auto& r : borrowHistory) {
            std::cout << "  [" << r.borrowDate << "] ID:" << r.itemId
                      << " \"" << r.itemTitle << "\""
                      << (r.returnDate.empty() ? " (active)" : " -> returned " + r.returnDate)
                      << "\n";
        }
    }
}

std::string Member::serialize() const {
    // MEMBER|id|name|email|phone|currentBorrows(space-sep)|historyCount|records...
    std::ostringstream oss;
    oss << "MEMBER|" << memberId << "|" << name << "|" << email << "|" << phone << "|";
    for (size_t i = 0; i < currentBorrows.size(); ++i) {
        if (i) oss << " ";
        oss << currentBorrows[i];
    }
    oss << "|" << borrowHistory.size();
    for (const auto& r : borrowHistory) {
        oss << "|" << r.itemId << "," << r.itemTitle << "," << r.borrowDate << "," << r.returnDate;
    }
    return oss.str();
}
