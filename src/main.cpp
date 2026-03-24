#include <iostream>
#include <string>
#include <limits>
#include "Library.h"

// ─────────────────────────────────────────────
//  Input helpers
// ─────────────────────────────────────────────
static int readInt(const std::string& prompt) {
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v) { std::cin.ignore(); return v; }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid number.\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

// ─────────────────────────────────────────────
//  Sub-menus
// ─────────────────────────────────────────────
static void menuAddItem(Library& lib) {
    std::cout << "\nAdd: (1) Book  (2) Magazine  (3) DVD\n";
    int choice = readInt("Choice: ");
    if (choice == 1) {
        std::string title  = readLine("Title  : ");
        std::string author = readLine("Author : ");
        int year           = readInt ("Year   : ");
        std::string isbn   = readLine("ISBN   : ");
        std::string genre  = readLine("Genre  : ");
        int pages          = readInt ("Pages  : ");
        lib.addBook(title, author, year, isbn, genre, pages);
    } else if (choice == 2) {
        std::string title    = readLine("Title    : ");
        std::string editor   = readLine("Editor   : ");
        int year             = readInt ("Year     : ");
        int issue            = readInt ("Issue No : ");
        std::string category = readLine("Category : ");
        lib.addMagazine(title, editor, year, issue, category);
    } else if (choice == 3) {
        std::string title    = readLine("Title    : ");
        std::string director = readLine("Director : ");
        int year             = readInt ("Year     : ");
        int duration         = readInt ("Duration (mins): ");
        std::string genre    = readLine("Genre    : ");
        std::string rating   = readLine("Rating   : ");
        lib.addDVD(title, director, year, duration, genre, rating);
    } else {
        std::cout << "Invalid choice.\n";
    }
}

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────
static void printMenu() {
    std::cout << R"(
╔══════════════════════════════╗
║    LIBRARY MANAGEMENT SYSTEM ║
╠══════════════════════════════╣
║  ITEMS                       ║
║  1. Add item                 ║
║  2. Remove item              ║
║  3. Search items             ║
║  4. List all items           ║
║  5. List available items     ║
║  6. Show item details        ║
╠══════════════════════════════╣
║  MEMBERS                     ║
║  7. Add member               ║
║  8. Remove member            ║
║  9. List all members         ║
║ 10. Show member details      ║
╠══════════════════════════════╣
║  TRANSACTIONS                ║
║ 11. Borrow item              ║
║ 12. Return item              ║
╠══════════════════════════════╣
║ 13. Save data                ║
║ 14. Load data                ║
║  0. Exit                     ║
╚══════════════════════════════╝
)";
    std::cout << "Choice: ";
}

int main() {
    Library lib("City Library");

    // Load any previously saved data
    lib.loadFromFile();

    // Seed some demo data if empty (comment out after first run)
    lib.addBook("The Pragmatic Programmer", "David Thomas", 2019,
                "978-0135957059", "Technology", 352);
    lib.addBook("Clean Code", "Robert C. Martin", 2008,
                "978-0132350884", "Technology", 464);
    lib.addMagazine("National Geographic", "Susan Goldberg", 2024, 101, "Science");
    lib.addDVD("Inception", "Christopher Nolan", 2010, 148, "Sci-Fi", "PG-13");
    lib.addMember("Aanya Sharma",   "aanya@email.com",  "9876543210");
    lib.addMember("Rohan Kulkarni", "rohan@email.com",  "9123456789");

    int choice;
    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: menuAddItem(lib); break;
            case 2: lib.removeItem(readInt("Item ID to remove: ")); break;
            case 3: lib.searchItems(readLine("Search query: ")); break;
            case 4: lib.listAllItems(); break;
            case 5: lib.listAvailableItems(); break;
            case 6: lib.showItem(readInt("Item ID: ")); break;
            case 7: {
                std::string name  = readLine("Name  : ");
                std::string email = readLine("Email : ");
                std::string phone = readLine("Phone : ");
                lib.addMember(name, email, phone);
                break;
            }
            case 8:  lib.removeMember(readInt("Member ID to remove: ")); break;
            case 9:  lib.listAllMembers(); break;
            case 10: lib.showMember(readInt("Member ID: ")); break;
            case 11: lib.borrowItem(readInt("Member ID: "), readInt("Item ID: ")); break;
            case 12: lib.returnItem(readInt("Member ID: "), readInt("Item ID: ")); break;
            case 13: lib.saveToFile(); break;
            case 14: lib.loadFromFile(); break;
            case 0:  std::cout << "Saving and exiting...\n"; lib.saveToFile(); break;
            default: std::cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
