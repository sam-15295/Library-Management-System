#include "Library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>

// ─────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────
Library::Library(const std::string& name,
                 const std::string& itemsFile,
                 const std::string& membersFile)
    : name(name), nextItemId(1), nextMemberId(1),
      itemsFile(itemsFile), membersFile(membersFile) {}

// ─────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────
std::string Library::currentDate() const {
    std::time_t t = std::time(nullptr);
    std::tm* tm = std::localtime(&t);
    std::ostringstream oss;
    oss << std::setfill('0')
        << (tm->tm_year + 1900) << "-"
        << std::setw(2) << (tm->tm_mon + 1) << "-"
        << std::setw(2) << tm->tm_mday;
    return oss.str();
}

LibraryItem* Library::findItem(int id) {
    for (auto& item : items)
        if (item->getId() == id) return item.get();
    return nullptr;
}

Member* Library::findMember(int id) {
    for (auto& m : members)
        if (m.getMemberId() == id) return &m;
    return nullptr;
}

// ─────────────────────────────────────────────
//  Add Items
// ─────────────────────────────────────────────
int Library::addBook(const std::string& title, const std::string& author, int year,
                     const std::string& isbn, const std::string& genre, int pages) {
    int id = nextItemId++;
    items.push_back(std::make_unique<Book>(id, title, author, year, isbn, genre, pages));
    std::cout << "Book added with ID " << id << "\n";
    return id;
}

int Library::addMagazine(const std::string& title, const std::string& editor, int year,
                         int issueNo, const std::string& category) {
    int id = nextItemId++;
    items.push_back(std::make_unique<Magazine>(id, title, editor, year, issueNo, category));
    std::cout << "Magazine added with ID " << id << "\n";
    return id;
}

int Library::addDVD(const std::string& title, const std::string& director, int year,
                    int durationMins, const std::string& genre, const std::string& rating) {
    int id = nextItemId++;
    items.push_back(std::make_unique<DVD>(id, title, director, year, durationMins, genre, rating));
    std::cout << "DVD added with ID " << id << "\n";
    return id;
}

bool Library::removeItem(int id) {
    auto it = std::remove_if(items.begin(), items.end(),
        [id](const std::unique_ptr<LibraryItem>& item) {
            return item->getId() == id && item->isAvailable();
        });
    if (it == items.end()) {
        std::cout << "Item not found or currently borrowed.\n";
        return false;
    }
    items.erase(it, items.end());
    std::cout << "Item " << id << " removed.\n";
    return true;
}

// ─────────────────────────────────────────────
//  Members
// ─────────────────────────────────────────────
int Library::addMember(const std::string& name,
                       const std::string& email, const std::string& phone) {
    int id = nextMemberId++;
    members.emplace_back(id, name, email, phone);
    std::cout << "Member added with ID " << id << "\n";
    return id;
}

bool Library::removeMember(int id) {
    auto it = std::find_if(members.begin(), members.end(),
        [id](const Member& m) {
            return m.getMemberId() == id && m.getCurrentBorrows().empty();
        });
    if (it == members.end()) {
        std::cout << "Member not found or has active borrows.\n";
        return false;
    }
    members.erase(it);
    std::cout << "Member " << id << " removed.\n";
    return true;
}

// ─────────────────────────────────────────────
//  Borrow / Return (polymorphism via virtual display)
// ─────────────────────────────────────────────
bool Library::borrowItem(int memberId, int itemId) {
    Member* member = findMember(memberId);
    LibraryItem* item = findItem(itemId);

    if (!member) { std::cout << "Member ID " << memberId << " not found.\n"; return false; }
    if (!item)   { std::cout << "Item ID "   << itemId   << " not found.\n"; return false; }
    if (!item->isAvailable()) { std::cout << "Item is currently not available.\n"; return false; }
    if (member->hasBorrowed(itemId)) { std::cout << "Member already has this item.\n"; return false; }

    if (!member->borrowItem(itemId, item->getTitle(), currentDate())) {
        std::cout << "Borrow limit (" << Member::MAX_BORROWS << ") reached.\n";
        return false;
    }
    item->setAvailable(false);
    std::cout << "\"" << item->getTitle() << "\" borrowed by "
              << member->getName() << " on " << currentDate() << "\n";
    return true;
}

bool Library::returnItem(int memberId, int itemId) {
    Member* member = findMember(memberId);
    LibraryItem* item = findItem(itemId);

    if (!member) { std::cout << "Member ID " << memberId << " not found.\n"; return false; }
    if (!item)   { std::cout << "Item ID "   << itemId   << " not found.\n"; return false; }
    if (!member->hasBorrowed(itemId)) {
        std::cout << "This member does not have that item.\n"; return false;
    }

    member->returnItem(itemId, currentDate());
    item->setAvailable(true);
    std::cout << "\"" << item->getTitle() << "\" returned by "
              << member->getName() << " on " << currentDate() << "\n";
    return true;
}

// ─────────────────────────────────────────────
//  Display (polymorphism — calls virtual display())
// ─────────────────────────────────────────────
void Library::searchItems(const std::string& query) const {
    std::cout << "\n=== Search results for \"" << query << "\" ===\n";
    bool found = false;
    for (const auto& item : items) {
        if (item->matchesQuery(query)) {
            item->display();   // << polymorphic call
            std::cout << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No items match your search.\n";
}

void Library::listAllItems() const {
    std::cout << "\n=== All Items in " << name << " (" << items.size() << ") ===\n";
    for (const auto& item : items) {
        item->display();   // << polymorphic call
        std::cout << "\n";
    }
}

void Library::listAvailableItems() const {
    std::cout << "\n=== Available Items ===\n";
    for (const auto& item : items) {
        if (item->isAvailable()) {
            item->display();
            std::cout << "\n";
        }
    }
}

void Library::listAllMembers() const {
    std::cout << "\n=== Members (" << members.size() << ") ===\n";
    for (const auto& m : members) {
        m.display();
        std::cout << "\n";
    }
}

void Library::showMember(int memberId) const {
    for (const auto& m : members) {
        if (m.getMemberId() == memberId) { m.display(); return; }
    }
    std::cout << "Member not found.\n";
}

void Library::showItem(int itemId) const {
    for (const auto& item : items) {
        if (item->getId() == itemId) { item->display(); return; }
    }
    std::cout << "Item not found.\n";
}

// ─────────────────────────────────────────────
//  File I/O
// ─────────────────────────────────────────────
bool Library::saveToFile() const {
    // Save items
    std::ofstream fItems(itemsFile);
    if (!fItems) { std::cerr << "Cannot open " << itemsFile << "\n"; return false; }
    fItems << nextItemId << "\n";
    for (const auto& item : items)
        fItems << item->serialize() << "\n";
    fItems.close();

    // Save members
    std::ofstream fMembers(membersFile);
    if (!fMembers) { std::cerr << "Cannot open " << membersFile << "\n"; return false; }
    fMembers << nextMemberId << "\n";
    for (const auto& m : members)
        fMembers << m.serialize() << "\n";
    fMembers.close();

    std::cout << "Data saved to " << itemsFile << " and " << membersFile << "\n";
    return true;
}

// Tokenise a pipe-delimited line
static std::vector<std::string> splitPipe(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string tok;
    while (std::getline(iss, tok, '|')) tokens.push_back(tok);
    return tokens;
}

bool Library::loadFromFile() {
    items.clear();
    members.clear();

    // Load items
    std::ifstream fItems(itemsFile);
    if (fItems) {
        fItems >> nextItemId;
        fItems.ignore();
        std::string line;
        while (std::getline(fItems, line)) {
            if (line.empty()) continue;
            auto t = splitPipe(line);
            if (t[0] == "BOOK" && t.size() >= 9) {
                auto b = std::make_unique<Book>(
                    std::stoi(t[1]), t[2], t[3], std::stoi(t[4]),
                    t[6], t[7], std::stoi(t[8]));
                b->setAvailable(t[5] == "1");
                items.push_back(std::move(b));
            } else if (t[0] == "MAGAZINE" && t.size() >= 8) {
                auto m = std::make_unique<Magazine>(
                    std::stoi(t[1]), t[2], t[3], std::stoi(t[4]),
                    std::stoi(t[6]), t[7]);
                m->setAvailable(t[5] == "1");
                items.push_back(std::move(m));
            } else if (t[0] == "DVD" && t.size() >= 9) {
                auto d = std::make_unique<DVD>(
                    std::stoi(t[1]), t[2], t[3], std::stoi(t[4]),
                    std::stoi(t[6]), t[7], t[8]);
                d->setAvailable(t[5] == "1");
                items.push_back(std::move(d));
            }
        }
    }

    // Load members
    std::ifstream fMembers(membersFile);
    if (fMembers) {
        fMembers >> nextMemberId;
        fMembers.ignore();
        std::string line;
        while (std::getline(fMembers, line)) {
            if (line.empty()) continue;
            auto t = splitPipe(line);
            if (t[0] != "MEMBER" || t.size() < 7) continue;

            Member mem(std::stoi(t[1]), t[2], t[3], t[4]);

            // current borrows (space-separated)
            std::istringstream cb(t[5]);
            std::string id;
            while (cb >> id) {
                // Re-borrow (history is restored below, just track IDs)
                // We only call the internal state hack to avoid re-triggering logic
                // so we cast and do direct manipulation via borrowItem with dummy data
                (void)id; // handled through history restore below
            }

            // history records
            int histCount = std::stoi(t[6]);
            for (int i = 0; i < histCount && (7 + i) < (int)t.size(); ++i) {
                std::istringstream rs(t[7 + i]);
                std::string part;
                std::vector<std::string> rp;
                while (std::getline(rs, part, ',')) rp.push_back(part);
                if (rp.size() >= 3) {
                    bool active = rp.size() < 4 || rp[3].empty();
                    mem.borrowItem(std::stoi(rp[0]), rp[1], rp[2]);
                    if (!active && rp.size() >= 4)
                        mem.returnItem(std::stoi(rp[0]), rp[3]);
                }
            }
            members.push_back(std::move(mem));
        }
    }

    std::cout << "Loaded " << items.size() << " items and "
              << members.size() << " members.\n";
    return true;
}
