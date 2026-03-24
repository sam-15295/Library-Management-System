#pragma once
#include <string>
#include <vector>

struct BorrowRecord {
    int itemId;
    std::string itemTitle;
    std::string borrowDate;
    std::string returnDate;   // empty if not returned yet
};

class Member {
    int memberId;
    std::string name;
    std::string email;
    std::string phone;
    std::vector<int> currentBorrows;       // item IDs currently borrowed
    std::vector<BorrowRecord> borrowHistory;

public:
    Member(int memberId, const std::string& name,
           const std::string& email, const std::string& phone);

    void display() const;
    std::string serialize() const;

    // Borrow / return
    bool borrowItem(int itemId, const std::string& itemTitle, const std::string& date);
    bool returnItem(int itemId, const std::string& returnDate);

    // Getters
    int getMemberId() const;
    std::string getName() const;
    std::string getEmail() const;
    const std::vector<int>& getCurrentBorrows() const;
    const std::vector<BorrowRecord>& getBorrowHistory() const;

    bool hasBorrowed(int itemId) const;

    static const int MAX_BORROWS = 5;
};
