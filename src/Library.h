#pragma once
#include "LibraryItem.h"
#include "Items.h"
#include "Member.h"
#include <vector>
#include <memory>
#include <string>

class Library {
    std::string name;
    std::vector<std::unique_ptr<LibraryItem>> items;
    std::vector<Member> members;

    int nextItemId;
    int nextMemberId;

    // File paths
    std::string itemsFile;
    std::string membersFile;

    // Helpers
    std::string currentDate() const;
    LibraryItem* findItem(int id);
    Member*      findMember(int id);

public:
    Library(const std::string& name,
            const std::string& itemsFile  = "items.dat",
            const std::string& membersFile = "members.dat");

    // ── Item management ──────────────────────
    int  addBook(const std::string& title, const std::string& author, int year,
                 const std::string& isbn, const std::string& genre, int pages);
    int  addMagazine(const std::string& title, const std::string& editor, int year,
                     int issueNo, const std::string& category);
    int  addDVD(const std::string& title, const std::string& director, int year,
                int durationMins, const std::string& genre, const std::string& rating);
    bool removeItem(int id);

    // ── Member management ────────────────────
    int  addMember(const std::string& name, const std::string& email,
                   const std::string& phone);
    bool removeMember(int id);

    // ── Borrow / Return ──────────────────────
    bool borrowItem(int memberId, int itemId);
    bool returnItem(int memberId, int itemId);

    // ── Search / Display ─────────────────────
    void searchItems(const std::string& query) const;
    void listAllItems() const;
    void listAvailableItems() const;
    void listAllMembers() const;
    void showMember(int memberId) const;
    void showItem(int itemId) const;

    // ── File I/O ─────────────────────────────
    bool saveToFile() const;
    bool loadFromFile();
};
