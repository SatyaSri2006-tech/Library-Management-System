#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
using namespace std;

// ==================== BOOK CLASS ====================
class Book {
public:
    int id;
    string title;
    string author;
    string isbn;
    bool isAvailable;

    Book() : id(0), isAvailable(true) {}
    Book(int id, string title, string author, string isbn)
        : id(id), title(title), author(author), isbn(isbn), isAvailable(true) {}

    void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | ISBN: " << isbn
             << " | Status: " << (isAvailable ? "Available" : "Issued")
             << endl;
    }
};

// ==================== MEMBER CLASS ====================
class Member {
public:
    int memberId;
    string name;
    string contact;
    vector<int> borrowedBookIds;

    Member() : memberId(0) {}
    Member(int id, string name, string contact)
        : memberId(id), name(name), contact(contact) {}

    void display() const {
        cout << "Member ID: " << memberId
             << " | Name: " << name
             << " | Contact: " << contact
             << " | Books Borrowed: " << borrowedBookIds.size()
             << endl;
    }
};

// ==================== BORROW RECORD CLASS ====================
class BorrowRecord {
public:
    int recordId;
    int memberId;
    int bookId;
    string issueDate;
    string returnDate;
    bool returned;

    BorrowRecord() : recordId(0), memberId(0), bookId(0), returned(false) {}
    BorrowRecord(int rid, int mid, int bid, string issue)
        : recordId(rid), memberId(mid), bookId(bid),
          issueDate(issue), returnDate(""), returned(false) {}

    void display() const {
        cout << "Record ID: " << recordId
             << " | Member ID: " << memberId
             << " | Book ID: " << bookId
             << " | Issued: " << issueDate
             << " | Returned: " << (returned ? returnDate : "Not Yet")
             << endl;
    }
};

// ==================== LIBRARY CLASS ====================
class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> records;
    int nextBookId = 1;
    int nextMemberId = 1;
    int nextRecordId = 1;

    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        return to_string(1900 + ltm->tm_year) + "-" +
               to_string(1 + ltm->tm_mon) + "-" +
               to_string(ltm->tm_mday);
    }

    void saveBooksToFile() {
        ofstream f("books.txt");
        for (auto& b : books)
            f << b.id << "|" << b.title << "|" << b.author << "|"
              << b.isbn << "|" << b.isAvailable << "\n";
    }

    void loadBooksFromFile() {
        ifstream f("books.txt");
        if (!f) return;
        string line;
        while (getline(f, line)) {
            Book b;
            size_t p1 = line.find('|'), p2 = line.find('|', p1+1),
                   p3 = line.find('|', p2+1), p4 = line.find('|', p3+1);
            b.id          = stoi(line.substr(0, p1));
            b.title       = line.substr(p1+1, p2-p1-1);
            b.author      = line.substr(p2+1, p3-p2-1);
            b.isbn        = line.substr(p3+1, p4-p3-1);
            b.isAvailable = stoi(line.substr(p4+1));
            books.push_back(b);
            if (b.id >= nextBookId) nextBookId = b.id + 1;
        }
    }

    void saveMembersToFile() {
        ofstream f("members.txt");
        for (auto& m : members)
            f << m.memberId << "|" << m.name << "|" << m.contact << "\n";
    }

    void loadMembersFromFile() {
        ifstream f("members.txt");
        if (!f) return;
        string line;
        while (getline(f, line)) {
            Member m;
            size_t p1 = line.find('|'), p2 = line.find('|', p1+1);
            m.memberId = stoi(line.substr(0, p1));
            m.name     = line.substr(p1+1, p2-p1-1);
            m.contact  = line.substr(p2+1);
            members.push_back(m);
            if (m.memberId >= nextMemberId) nextMemberId = m.memberId + 1;
        }
    }

    void saveRecordsToFile() {
        ofstream f("records.txt");
        for (auto& r : records)
            f << r.recordId << "|" << r.memberId << "|" << r.bookId << "|"
              << r.issueDate << "|" << r.returnDate << "|" << r.returned << "\n";
    }

    void loadRecordsFromFile() {
        ifstream f("records.txt");
        if (!f) return;
        string line;
        while (getline(f, line)) {
            BorrowRecord r;
            size_t p1=line.find('|'), p2=line.find('|',p1+1),
                   p3=line.find('|',p2+1), p4=line.find('|',p3+1),
                   p5=line.find('|',p4+1);
            r.recordId   = stoi(line.substr(0,p1));
            r.memberId   = stoi(line.substr(p1+1,p2-p1-1));
            r.bookId     = stoi(line.substr(p2+1,p3-p2-1));
            r.issueDate  = line.substr(p3+1,p4-p3-1);
            r.returnDate = line.substr(p4+1,p5-p4-1);
            r.returned   = stoi(line.substr(p5+1));
            records.push_back(r);
            if (r.recordId >= nextRecordId) nextRecordId = r.recordId + 1;
        }
    }

public:
    Library() {
        loadBooksFromFile();
        loadMembersFromFile();
        loadRecordsFromFile();
    }

    // ---- BOOK OPERATIONS ----
    void addBook(string title, string author, string isbn) {
        books.emplace_back(nextBookId++, title, author, isbn);
        saveBooksToFile();
        cout << "Book added successfully!\n";
    }

    void displayAllBooks() {
        if (books.empty()) { cout << "No books found.\n"; return; }
        cout << "\n===== ALL BOOKS =====\n";
        for (auto& b : books) b.display();
    }

    void searchByTitle(string keyword) {
        transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);
        cout << "\n===== SEARCH RESULTS (Title: " << keyword << ") =====\n";
        bool found = false;
        for (auto& b : books) {
            string t = b.title;
            transform(t.begin(), t.end(), t.begin(), ::tolower);
            if (t.find(keyword) != string::npos) { b.display(); found = true; }
        }
        if (!found) cout << "No books found.\n";
    }

    void searchByAuthor(string keyword) {
        transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);
        cout << "\n===== SEARCH RESULTS (Author: " << keyword << ") =====\n";
        bool found = false;
        for (auto& b : books) {
            string a = b.author;
            transform(a.begin(), a.end(), a.begin(), ::tolower);
            if (a.find(keyword) != string::npos) { b.display(); found = true; }
        }
        if (!found) cout << "No books found.\n";
    }

    // ---- MEMBER OPERATIONS ----
    void addMember(string name, string contact) {
        members.emplace_back(nextMemberId++, name, contact);
        saveMembersToFile();
        cout << "Member added successfully!\n";
    }

    void displayAllMembers() {
        if (members.empty()) { cout << "No members found.\n"; return; }
        cout << "\n===== ALL MEMBERS =====\n";
        for (auto& m : members) m.display();
    }

    // ---- ISSUE & RETURN ----
    void issueBook(int memberId, int bookId) {
        Member* member = nullptr;
        Book* book = nullptr;

        for (auto& m : members) if (m.memberId == memberId) { member = &m; break; }
        for (auto& b : books)   if (b.id == bookId)         { book   = &b; break; }

        if (!member) { cout << "Member not found!\n"; return; }
        if (!book)   { cout << "Book not found!\n";   return; }
        if (!book->isAvailable) { cout << "Book is already issued!\n"; return; }

        book->isAvailable = false;
        member->borrowedBookIds.push_back(bookId);
        records.emplace_back(nextRecordId++, memberId, bookId, getCurrentDate());

        saveBooksToFile();
        saveRecordsToFile();
        cout << "Book issued successfully!\n";
    }

    void returnBook(int memberId, int bookId) {
        Member* member = nullptr;
        Book* book = nullptr;

        for (auto& m : members) if (m.memberId == memberId) { member = &m; break; }
        for (auto& b : books)   if (b.id == bookId)         { book   = &b; break; }

        if (!member) { cout << "Member not found!\n"; return; }
        if (!book)   { cout << "Book not found!\n";   return; }

        bool recordFound = false;
        for (auto& r : records) {
            if (r.memberId == memberId && r.bookId == bookId && !r.returned) {
                r.returned = true;
                r.returnDate = getCurrentDate();
                recordFound = true;
                break;
            }
        }
        if (!recordFound) { cout << "No active borrow record found!\n"; return; }

        book->isAvailable = true;
        auto& ids = member->borrowedBookIds;
        ids.erase(remove(ids.begin(), ids.end(), bookId), ids.end());

        saveBooksToFile();
        saveRecordsToFile();
        cout << "Book returned successfully!\n";
    }

    void displayAllRecords() {
        if (records.empty()) { cout << "No records found.\n"; return; }
        cout << "\n===== BORROW RECORDS =====\n";
        for (auto& r : records) r.display();
    }
};

// ==================== MAIN MENU ====================
int main() {
    Library lib;
    int choice;

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Search Book by Author\n";
        cout << "5. Add Member\n";
        cout << "6. Display All Members\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "9. View All Borrow Records\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title, author, isbn;
            cout << "Title: "; getline(cin, title);
            cout << "Author: "; getline(cin, author);
            cout << "ISBN: "; getline(cin, isbn);
            lib.addBook(title, author, isbn);

        } else if (choice == 2) {
            lib.displayAllBooks();

        } else if (choice == 3) {
            string kw; cout << "Enter title keyword: "; getline(cin, kw);
            lib.searchByTitle(kw);

        } else if (choice == 4) {
            string kw; cout << "Enter author keyword: "; getline(cin, kw);
            lib.searchByAuthor(kw);

        } else if (choice == 5) {
            string name, contact;
            cout << "Name: "; getline(cin, name);
            cout << "Contact: "; getline(cin, contact);
            lib.addMember(name, contact);

        } else if (choice == 6) {
            lib.displayAllMembers();

        } else if (choice == 7) {
            int mid, bid;
            cout << "Member ID: "; cin >> mid;
            cout << "Book ID: "; cin >> bid;
            lib.issueBook(mid, bid);

        } else if (choice == 8) {
            int mid, bid;
            cout << "Member ID: "; cin >> mid;
            cout << "Book ID: "; cin >> bid;
            lib.returnBook(mid, bid);

        } else if (choice == 9) {
            lib.displayAllRecords();
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
