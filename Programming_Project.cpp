#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Requirement: Data Structure 
struct Book {
    string id;
    string title;
    string author;
    double price = 0.0;
    int quantity = 0;
};

const int MAX_BOOKS = 100; // Requirement: Arrays (Fixed size) 

// Function Prototypes (Requirement: Functions) 
void loadData(Book books[], int& count);
void saveData(const Book books[], int count);
void addBook(Book books[], int& count);
void displayBooks(const Book books[], int count);
void searchBook(const Book books[], int count);
void updateBook(Book books[], int count);
void deleteBook(Book books[], int& count);

int main() {
    Book inventory[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    // Requirement: Files operation (Read data on startup) 
    loadData(inventory, bookCount);

    // Requirement: Repetition (do-while loop for menu) 
    do {
        cout << "\n=========================================\n";
        cout << "   BOOKSTORE INVENTORY MANAGEMENT SYSTEM\n";
        cout << "=========================================\n";
        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book Stock/Price\n";
        cout << "5. Delete Book\n";
        cout << "6. Exit & Save\n";
        cout << "Enter your choice: ";
        while (!(cin >> choice) || choice < 1 || choice > 6) {
            cout << "Invalid input! Please enter a number between 1 and 6.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        // Requirement: Selection (switch-case) 
        switch (choice) {
        case 1:
            addBook(inventory, bookCount);
            break;
        case 2:
            displayBooks(inventory, bookCount);
            break;
        case 3:
            searchBook(inventory, bookCount);
            break;
        case 4:
            updateBook(inventory, bookCount);
            break;
        case 5:
            deleteBook(inventory, bookCount);
            break;
        case 6:
            // Requirement: Files operation (Write data on exit) 
            saveData(inventory, bookCount);
            cout << "Data saved. Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

// 1. Function to Load Data from Text File
void loadData(Book books[], int& count) {
    ifstream inFile("inventory.txt");
    if (!inFile) {
        cout << "No existing data file found. Starting fresh.\n";
        return;
    }

    // Requirement: Repetition (while loop)
    while (inFile >> books[count].id) {
        inFile.ignore(); // clear buffer
        getline(inFile, books[count].title);
        getline(inFile, books[count].author);
        inFile >> books[count].price;
        inFile >> books[count].quantity;
        count++;
    }
    inFile.close();
}

// 2. Function to Save Data to Text File
void saveData(const Book books[], int count) {
    ofstream outFile("inventory.txt");
    // Requirement: Repetition (for loop)
    for (int i = 0; i < count; i++) {
        outFile << books[i].id << endl;
        outFile << books[i].title << endl;
        outFile << books[i].author << endl;
        outFile << books[i].price << endl;
        outFile << books[i].quantity << endl;
    }
    outFile.close();
}

// 3. Function to Add a Book
void addBook(Book books[], int& count) {
    if (count >= MAX_BOOKS) {
        cout << "Inventory full! Cannot add more books.\n";
        return;
    }

    cout << "\n--- Add New Book ---\n";

    string newID;
    bool idExists;
    do {
        idExists = false;
        cout << "Enter Book ID (e.g., B001): ";
        cin >> newID;

        // Check if ID already exists
        for (int i = 0; i < count; i++) {
            if (books[i].id == newID) {
                cout << "ID already exists! Please use a different ID.\n";
                idExists = true;
                break;
            }
        }
    } while (idExists);

    books[count].id = newID;
    cin.ignore(); // Clear buffer

    cout << "Enter Title: ";
    // Requirement: Strings (getline for spaces) 
    getline(cin, books[count].title);

    cout << "Enter Author: ";
    getline(cin, books[count].author);

    cout << "Enter Price (RM): ";
    while (true) {
        if (!(cin >> books[count].price)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        else if (books[count].price < 0) {
            cout << "Price cannot be negative! Please try again.\n";
        }
        else {
            break;
        }
    }

    cout << "Enter Quantity: ";
    while (true) {
        if (!(cin >> books[count].quantity)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        else if (books[count].quantity < 0) {
            cout << "Quantity cannot be negative! Please try again.\n";
        }
        else {
            break;
        }
    }

    count++;
    cout << "Book added successfully!\n";
    cin.ignore();
}

// 4. Function to Display All Books
void displayBooks(const Book books[], int count) {
    if (count == 0) {
        cout << "Inventory is empty.\n";
        return;
    }

    cout << "\n--------------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(30) << "Title" << setw(20) << "Author" << setw(10) << "Price" << "Qty\n";
    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(10) << books[i].id
            << setw(30) << books[i].title
            << setw(20) << books[i].author
            << fixed << setprecision(2) << setw(10) << books[i].price
            << books[i].quantity << endl;
    }
}

// 5. Function to Search Book by ID
void searchBook(const Book books[], int count) {
    string searchID;
    bool found = false;

    cout << "Enter Book ID to search: ";
    cin >> searchID;

    for (int i = 0; i < count; i++) {
        // Requirement: Strings (Comparison)
        if (books[i].id == searchID) {
            cout << "\nBook Found!\n";
            cout << "Title: " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;
            cout << "Price: RM " << books[i].price << endl;
            cout << "Quantity: " << books[i].quantity << endl;
            found = true;
            break;
        }
    }

    // Requirement: Selection (if-else)
    if (!found) {
        cout << "Book with ID " << searchID << " not found.\n";
    }
}

// 6. Function to Update Book
void updateBook(Book books[], int count) {
    string searchID;
    bool found = false;
    int choice;

    cout << "Enter Book ID to update: ";
    cin >> searchID;

    for (int i = 0; i < count; i++) {
        if (books[i].id == searchID) {

            found = true;
            cout << "\nBook found!\n";
            cout << "Title    : " << books[i].title << endl;
            cout << "Quantity : " << books[i].quantity << endl;
            cout << "Price    : RM " << books[i].price << endl;

            cout << "\nWhat do you want to update?\n";
            cout << "1. Quantity only\n";
            cout << "2. Price only\n";
            cout << "3. Quantity and Price\n";
            cout << "Enter choice: ";
            while (!(cin >> choice)) {
                cout << "Invalid input! Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            switch (choice) {
            case 1:
                cout << "Enter Quantity: ";
                while (true) {
                    if (!(cin >> books[i].quantity)) {
                        cout << "Invalid input! Please enter a number.\n";
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    else if (books[i].quantity < 0) {
                        cout << "Quantity cannot be negative! Please try again.\n";
                    }
                    else {
                        break;
                    }
                }
                break;

            case 2:
                cout << "Enter Price (RM): ";
                while (true) {
                    if (!(cin >> books[i].price)) {
                        cout << "Invalid input! Please enter a number.\n";
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    else if (books[i].price < 0) {
                        cout << "Price cannot be negative! Please try again.\n";
                    }
                    else {
                        break;
                    }
                }
                break;

            case 3:
                cout << "Enter Quantity: ";
                while (true) {
                    if (!(cin >> books[i].quantity)) {
                        cout << "Invalid input! Please enter a number.\n";
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    else if (books[i].quantity < 0) {
                        cout << "Quantity cannot be negative! Please try again.\n";
                    }
                    else {
                        break;
                    }
                }

                cout << "Enter Price (RM): ";
                while (true) {
                    if (!(cin >> books[i].price)) {
                        cout << "Invalid input! Please enter a number.\n";
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    else if (books[i].price < 0) {
                        cout << "Price cannot be negative! Please try again.\n";
                    }
                    else {
                        break;
                    }
                }
                break;

            default:
                cout << "Invalid choice.\n";
                return;
            }

            cout << "\nBook updated successfully!\n";
            break;
        }
    }

    if (!found)
        cout << "Book not found.\n";
}

// 7. Function to Delete Book
void deleteBook(Book books[], int& count) {
    string searchID;
    int foundIndex = -1;

    cout << "Enter Book ID to delete: ";
    cin >> searchID;

    for (int i = 0; i < count; i++) {
        if (books[i].id == searchID) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        // Shift array elements to remove the gap
        for (int i = foundIndex; i < count - 1; i++) {
            books[i] = books[i + 1];
        }
        count--;
        cout << "Book deleted successfully.\n";
    }
    else {
        cout << "Book with ID " << searchID << " not found.\n";
    }
}