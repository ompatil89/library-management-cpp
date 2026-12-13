#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

class Book {
    int id;
    string title, author;
    bool issued;
public:
    Book(int i, string t, string a, bool s = false)
        : id(i), title(t), author(a), issued(s) {}
    int getId() const { return id; }
    bool isIssued() const { return issued; }
    void setIssued(bool s) { issued = s; }
    void show() const {
        cout << id << " | " << title << " | " << author
             << " | " << (issued ? "Issued" : "Available") << endl;
    }
    void save(ofstream &f) const {
        f << id << '\n' << title << '\n' << author << '\n' << issued << '\n';
    }
};

class Library {
    vector<Book> books;
    const string file = "books.txt";

    Book *find(int id) {
        for (Book &b : books)
            if (b.getId() == id) return &b;
        return nullptr;
    }
    void save() const {
        ofstream f(file);
        for (const Book &b : books) b.save(f);
    }
public:
    Library() {
        ifstream f(file);
        string id, t, a, s;
        while (getline(f, id) && getline(f, t) && getline(f, a) && getline(f, s))
            books.push_back(Book(stoi(id), t, a, s == "1"));
    }
    void add(int id, const string &t, const string &a) {
        if (find(id)) { cout << "ID already exists" << endl; return; }
        books.push_back(Book(id, t, a));
        save();
        cout << "Book added" << endl;
    }
    void list() const {
        if (books.empty()) cout << "No books" << endl;
        for (const Book &b : books) b.show();
    }
    void setStatus(int id, bool issue) {
        Book *b = find(id);
        if (!b) cout << "Book not found" << endl;
        else if (b->isIssued() == issue)
            cout << (issue ? "Already issued" : "Book was not issued") << endl;
        else {
            b->setIssued(issue);
            save();
            cout << (issue ? "Book issued" : "Book returned") << endl;
        }
    }
};

int readInt(const string &msg) {
    int n;
    cout << msg;
    while (!(cin >> n)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return n;
}

int main() {
    Library lib;
    while (true) {
        cout << "\n1.Add 2.List 3.Issue 4.Return 5.Exit\n";
        int ch = readInt("Choice: ");
        if (ch == 1) {
            int id = readInt("Book ID: ");
            string t, a;
            cout << "Title: ";
            getline(cin, t);
            cout << "Author: ";
            getline(cin, a);
            lib.add(id, t, a);
        } else if (ch == 2) lib.list();
        else if (ch == 3) lib.setStatus(readInt("Book ID: "), true);
        else if (ch == 4) lib.setStatus(readInt("Book ID: "), false);
        else if (ch == 5) break;
        else cout << "Invalid choice" << endl;
    }
    return 0;
}
