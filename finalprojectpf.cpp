#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>

using namespace std;

#define spaces "    "

const int MAX_STUDENTS = 1000;
const int MAX_BOOKS = 1000;
const int NUM_SUBJECTS = 5;
const float FINE_PER_DAY = 10.50; 

struct Student {
    string studentID;
    string name;
    int marks[NUM_SUBJECTS];
    float average;
    int attendance;
    float totalFinesPaid;
};

struct Book {
    string bookID;
    string title;
    string author;
    float price;
    bool issued;
    int daysOverdue; 
};

vector<Student> students;
vector<Book> books;
float totalUniversityRevenue = 0.0;

bool CaseInsensitivity(string arr1, string arr2);
string IDvalidation(string inputID, char type);
void addStudent();
void viewStudents();
void searchStudent();
void markAttendance();
void gradingSystem();

void addBook();
void viewAllBooks(); 
void updateBook();
void deleteBook();
void searchBook();
void issueBook();
void collectFine();

void saveData();
void loadData();
void showDashboard();

bool CaseInsensitivity(string arr1, string arr2) {
    if (arr2.length() > arr1.length()) {
        return false;
    }
    for (size_t i = 0; i <= arr1.length() - arr2.length(); i++) {
        bool match = true;
        for (size_t j = 0; j < arr2.length(); j++) {
            char c1 = arr1[i + j];
            char c2 = arr2[j];
            if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
            if (c2 >= 'A' && c2 <= 'Z') c2 += 32;

            if (c1 != c2) {
                match = false;
                break;
            }
        }
        if (match) return true; 
    }
    return false;
}

string IDvalidation(string inputID, char type) {
    if (inputID.length() != 6) return "";
    string ID = inputID;
    for (int i = 0; i < 2; i++) {
        if (ID[i] >= 'a' && ID[i] <= 'z') {
            ID[i] = ID[i] - 32;
        }
    }
    if (type == 'S') {
        if (ID[0] != 'S' || ID[1] != 'T') return "";
    }
    else if (type == 'B') {
        if (ID[0] != 'B' || ID[1] != 'K') return "";
    }
    for (int i = 2; i < 6; i++) {
        if (ID[i] < '0' || ID[i] > '9') return "";
    }
    return ID;
}

void addStudent() {
    if (students.size() >= MAX_STUDENTS) {
        cout << spaces << "ERROR: Student capacity full!" << endl;
        return;
    }
    Student s;
    string tempID;
    bool alreadyExists;
    do {
        alreadyExists = false; 
        cout << spaces << "Enter Student ID (ST1111): ";
        cin >> tempID;
        string formatID = IDvalidation(tempID, 'S');
        if (formatID.empty()) {
            cout << spaces << "ERROR!!! Use format ST followed by 4 digits." << endl;
            alreadyExists = true; 
            continue;
        }
        for (const auto& existingStudent : students) {
            if (existingStudent.studentID == formatID) {
                cout << spaces << "ERROR!!! Student ID " << formatID << " is already registered to " << existingStudent.name << "." << endl;
                alreadyExists = true;
                break;
            }
        }
        if (!alreadyExists) {
            s.studentID = formatID;
        }
    } while (alreadyExists);

    cout << spaces << "Enter Student Name: ";
    cin.ignore();
    getline(cin, s.name);

    for (int i = 0; i < NUM_SUBJECTS; i++) {
        cout << spaces << "Enter Marks for Subject " << i + 1 << " (0-100): ";
        while (!(cin >> s.marks[i]) || s.marks[i] < 0 || s.marks[i] > 100) {
            cout << spaces << "Invalid Marks! Enter a number between 0-100: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    s.attendance = 0;
    s.average = 0;
    s.totalFinesPaid = 0;
    students.push_back(s);
    cout << spaces << "Student Registered Successfully!" << endl;
}

void viewStudents() {
    if (students.empty()) {
        cout << spaces << "SORRY!!! No students registered yet." << endl;
        return;
    }
    cout << endl << spaces << "--------------------- STUDENT DIRECTORY ---------------------" << endl;
    cout << spaces << left << setw(10) << "ID" << setw(25) << "NAME" << setw(15) << "ATTENDANCE" << "FINES PAID" << endl;
    for (const auto& s : students) {
        cout << spaces << left << setw(10) << s.studentID
            << setw(25) << s.name
            << setw(15) << s.attendance
            << "$" << fixed << setprecision(2) << s.totalFinesPaid << endl;
    }
}

void gradingSystem() {
    if (students.empty()) {
        cout << spaces << "No student data available for grading." << endl;
        return;
    }
    cout << endl << spaces << "--- ACADEMIC PERFORMANCE REPORT ---" << endl;
    for (auto& s : students) {
        int sum = 0;
        for (int i = 0; i < NUM_SUBJECTS; i++) sum += s.marks[i];
        s.average = static_cast<float>(sum) / NUM_SUBJECTS;

        string grade;
        if (s.average >= 85) grade = "A+";
        else if (s.average >= 70) grade = "A";
        else if (s.average >= 50) grade = "B";
        else grade = "F";

        cout << spaces << "ID: " << s.studentID << " | Name: " << setw(15) << s.name;
        cout << " | Avg: " << fixed << setprecision(2) << s.average;
        cout << " | Grade: " << grade << endl;
    }
}

void markAttendance() {
    string id;
    cout << spaces << "Enter Student ID to mark Attendance: ";
    cin >> id;
    id = IDvalidation(id, 'S');
    for (auto& s : students) {
        if (s.studentID == id) {
            s.attendance++;
            cout << spaces << "Success! " << s.name << " attendance marked. Total: " << s.attendance << endl;
            return;
        }
    }
    cout << spaces << "ERROR!!! Student not found." << endl;
}

void searchStudent() {
    if (students.empty()) { cout << spaces << "No students to search!" << endl; return; }
    string query;
    cout << spaces << "Enter Student Name or ID to search: ";
    cin.ignore();
    getline(cin, query);

    cout << endl << spaces << "Search Results:" << endl;
    bool found = false;
    for (const auto& s : students) {
        if (CaseInsensitivity(s.name, query) || s.studentID == query) {
            cout << spaces << "ID: " << s.studentID << " | Name: " << s.name << " | Avg: " << s.average << endl;
            found = true;
        }
    }
    if (!found) cout << spaces << "No student matching '" << query << "' found." << endl;
}

void addBook() {
    if (books.size() >= MAX_BOOKS) {
        cout << spaces << "ERROR: Library capacity full!" << endl;
        return;
    }
    Book b;
    string tempID;
    do {
        cout << spaces << "Enter Book ID (BK1111): ";
        cin >> tempID;
        string formatID = IDvalidation(tempID, 'B');
        if (formatID.empty()) {
            cout << spaces << "ERROR!!! Use format BK followed by 4 digits." << endl;
            continue;
        }
        b.bookID = formatID;
        break;
    } while (true);

    cout << spaces << "Enter Book Title: ";
    cin.ignore();
    getline(cin, b.title);
    cout << spaces << "Enter Author Name: ";
    getline(cin, b.author);
    cout << spaces << "Enter Book Price: ";
    while (!(cin >> b.price) || b.price < 0) {
        cout << spaces << "Invalid Price! Enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    b.issued = false;
    b.daysOverdue = 0;
    books.push_back(b);
    cout << spaces << "Book Added Successfully to Catalog!" << endl;
}

void viewAllBooks() {
    if (books.empty()) {
        cout << spaces << "SORRY!!! No books in the catalog." << endl;
        return;
    }
    cout << endl << spaces << "-------------------------- LIBRARY CATALOG --------------------------" << endl;
    cout << spaces << left << setw(10) << "ID" << setw(25) << "TITLE" << setw(15) << "AUTHOR" << setw(10) << "PRICE" << "STATUS" << endl;
    for (const auto& b : books) {
        cout << spaces << left << setw(10) << b.bookID;
        if (b.title.length() > 22) {
            cout << setw(25) << (b.title.substr(0, 22) + "..");
        }
        else {
            cout << setw(25) << b.title;
        }
        if (b.author.length() > 12) {
            cout << setw(15) << (b.author.substr(0, 12) + "..");
        }
        else {
            cout << setw(15) << b.author;
        }
        cout << setw(10) << b.price;
        cout << (b.issued ? "OUT" : "AVAILABLE") << endl;
    }
}

void updateBook() {
    string id;
    cout << spaces << "Enter Book ID to Update: ";
    cin >> id;
    id = IDvalidation(id, 'B');

    for (auto& b : books) {
        if (b.bookID == id) {
            cout << spaces << "Currently Editing: " << b.title << endl;
            cout << spaces << "1. Change Title" << endl;
            cout << spaces << "2. Change Price" << endl;
            cout << spaces << "3. Change Author" << endl;
            cout << spaces << "Choice: ";
            int choice;
            cin >> choice;
            while (!cin) {
                cout << spaces << "Please enter an integer!!!" << endl;
                cout << spaces << "Please enter a valid Choice: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin >> choice;
            }
            cin.ignore();
            if (choice == 1) {
                cout << spaces << "Enter New Title: ";
                getline(cin, b.title);
            }
            else if (choice == 2) {
                cout << spaces << "Enter New Price: ";
                cin >> b.price;
                while (!cin) {
                    cout << spaces << "Please enter an integer!!!" << endl;
                    cout << spaces << "Please enter a valid Choice: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin >> b.price;
                }
            }
            else if (choice == 3) {
                cout << spaces << "Enter New Author: ";
                getline(cin, b.author);
            }
            while (choice < 1 || choice > 3) {
                cout << spaces << "ERROR!!! Enter Valid Choice: ";
                cin >> choice;
            }
            cout << spaces << "Book record updated successfully!" << endl;
            return;
        }
    }
    cout << spaces << "Book Not Found!" << endl;
}

void issueBook() {
    string id;
    cout << spaces << "Enter Book ID to Issue (BK1111): ";
    cin >> id;
    id = IDvalidation(id, 'B');
    if (id == "") {
        cout << spaces << "ERROR!!! Invalid ID format." << endl;
        return;
    }
    for (auto& b : books) {
        if (b.bookID == id) {
            if (b.issued) {
                cout << spaces << "SORRY!!! This book is already issued to someone else." << endl;
            }
            else {
                b.issued = true;
                cout << spaces << "SUCCESS!!! Book '" << b.title << "' has been issued." << endl;
            }
            return;
        }
    }
    cout << spaces << "ERROR!!! Book not found in catalog." << endl;
}

void searchBook() {
    if (books.empty()) { cout << spaces << "Library is empty!" << endl; return; }
    string query;
    cout << spaces << "Enter Book Title or ID to search: ";
    cin.ignore();
    getline(cin, query);

    bool found = false;
    for (const auto& b : books) {
        if (CaseInsensitivity(b.title, query) || b.bookID == query) {
            cout << spaces << "Found: [" << b.bookID << "] " << b.title << " by " << b.author << endl;
            found = true;
        }
    }
    if (!found) cout << spaces << "Book not found." << endl;
}

void deleteBook() {
    string id;
    cout << spaces << "Enter Book ID to DELETE: ";
    cin >> id;
    id = IDvalidation(id, 'B');
    for (int i = 0; i < books.size(); i++) {
        if (books[i].bookID == id) {
            cout << spaces << "Are you sure you want to delete '" << books[i].title << "'? (y/n): ";
            char confirm; 
            cin >> confirm;
            while (tolower(confirm) != 'y' && tolower(confirm) != 'n') {
                cout << spaces << "INVALID INPUT!!!" << endl;
                cout << spaces << "Please enter either Y or N: ";
                cin >> confirm;
            }
            if (tolower(confirm) == 'y') {
                books.erase(books.begin() + i);
                cout << spaces << "Book Deleted Successfully!" << endl;
            }
            else {
                cout << spaces << "Book Not Deleted." << endl;
            }
            return;
        }
    }
    cout << spaces << "Book ID not found." << endl;
}

void collectFine() {
    string id;
    cout << spaces << "Enter Book ID being returned: ";
    cin >> id;
    id = IDvalidation(id, 'B');
    for (auto& b : books) {
        if (b.bookID == id && b.issued) {
            int days;
            cout << spaces << "How many days overdue? ";
            cin >> days;
            while (!cin)
            {
                cout << spaces << "Please enter an integer!!!" << endl;
                cout << spaces << "Please enter a valid Choice: ";
                cin.clear();
                cin.ignore(numeric_limits<int>::max(), '\n');
                cin >> days;
            }
            while (days < 0) {
                cout << spaces << "Please enter a valid Choice: ";
                cin >> days;
            }
            if (days > 0) {
                float fine = days * FINE_PER_DAY;
                cout << spaces << "LATE RETURN! Fine calculated: $" << fine << endl;
                totalUniversityRevenue += fine;
            }
            b.issued = false;
            cout << spaces << "Book Returned Successfully!" << endl;
            return;
        }
    }
    cout << spaces << "Invalid Return Attempt!" << endl;
}

void showDashboard() {
    int issuedCount = 0;
    for (const auto& b : books) if (b.issued) issuedCount++;
    cout << endl << spaces << "================ STATUS DASHBOARD ================" << endl;
    cout << spaces << " Total Students:   " << students.size() << " / " << MAX_STUDENTS << endl;
    cout << spaces << " Total Books:      " << books.size() << " / " << MAX_BOOKS << endl;
    cout << spaces << " Books Issued:     " << issuedCount << endl;
    cout << spaces << " Available Books:  " << books.size() - issuedCount << endl;
    cout << spaces << " Total Revenue:    $" << fixed << setprecision(2) << totalUniversityRevenue << endl;
    cout << spaces << "===================================================" << endl;
}

void saveData() {
    ofstream bFile("books.txt");
    for (const auto& b : books) {
        bFile << b.bookID << "|" << b.price << "|" << b.issued << "|" << b.author << "|" << b.title << endl;
    }
    bFile.close();

    ofstream sFile("students.txt");
    for (const auto& s : students) {
        sFile << s.studentID << "|" << s.attendance << "|" << s.totalFinesPaid << "|" << s.name << endl;
    }
    sFile.close();
}

void loadData() {
    ifstream bFile("books.txt");
    string line;
    while (getline(bFile, line)) {
        stringstream ss(line);
        Book b;
        string issuedStr;
        getline(ss, b.bookID, '|');
        ss >> b.price; ss.ignore();
        ss >> b.issued; ss.ignore();
        getline(ss, b.author, '|');
        getline(ss, b.title);
        if (!b.bookID.empty()) books.push_back(b);
    }
    bFile.close();

    ifstream sFile("students.txt");
    while (getline(sFile, line)) {
        stringstream ss(line);
        Student s;
        getline(ss, s.studentID, '|');
        ss >> s.attendance; ss.ignore();
        ss >> s.totalFinesPaid; ss.ignore();
        getline(ss, s.name);
        if (!s.studentID.empty()) students.push_back(s);
    }
    sFile.close();
}

int main() {
    loadData();
    int choice;

    do {
        cout << endl;
        cout << spaces << "===============================================" << endl;
        cout << spaces << "         UNIVERSITY MANAGEMENT SYSTEM          " << endl;
        cout << spaces << "===============================================" << endl;
        cout << spaces << "1.  Register New Student" << endl;
        cout << spaces << "2.  View Student" << endl;
        cout << spaces << "3.  Academic Grading System" << endl;
        cout << spaces << "4.  Mark Attendance" << endl;
        cout << spaces << "5.  Search Student" << endl;
        cout << spaces << "6.  Add Book to Library" << endl;
        cout << spaces << "7.  View Books" << endl;
        cout << spaces << "8.  Update Book Info" << endl;
        cout << spaces << "9.  Issue A Book" << endl;
        cout << spaces << "10. Search Book" << endl;
        cout << spaces << "11. Delete Book" << endl;
        cout << spaces << "12. Return Book & Collect Fines" << endl;
        cout << spaces << "13. View Revenue Dashboard" << endl;
        cout << spaces << "0.  Exit & Save All Data" << endl;
        cout << spaces << "--------------------------" << endl;
        cout << spaces << "Enter Option: ";

        while (!(cin >> choice)) {
            cout << spaces << "Please enter an integer!!!" << endl;
            cout << spaces << "Please enter a valid Choice: ";
            cin.clear();
            cin.ignore(numeric_limits<int>::max(), '\n');
            cin >> choice;
        }
        cin.ignore();

        switch (choice) 
        {
        case 1: 
            addStudent(); 
            break;
        case 2: 
            viewStudents(); 
            break;
        case 3: 
            gradingSystem(); 
            break;
        case 4: 
            markAttendance(); 
            break;
        case 5: 
            searchStudent();
            break;
        case 6: 
            addBook();
            break;
        case 7: 
            viewAllBooks();
            break;
        case 8: 
            updateBook();
            break;
        case 9: 
            issueBook(); 
            break;
        case 10:
            searchBook();
            break;
        case 11:
            deleteBook();
            break;
        case 12:
            collectFine();
            break;
        case 13:
            showDashboard();
            break;
        case 0: 
            break;
        default: 
            cout << spaces << "Invalid Choice! Try again." << endl;
        }
    } while (choice != 0);
    saveData();
    cout << endl << spaces << "All records saved to database." << endl;
    cout << spaces << "Program Ended!!! Bye Bye!!!";
    return 0;
}