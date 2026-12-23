#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

const int MAX_ITEMS = 100;
const string FILE_NAME = "campus_items.txt";

// Structure to store item information
struct Item {
    int id;
    string type;
    string name;
    string category;
    string description;
    string location;
    string date;
    string contact;
    string status;
};

Item items[MAX_ITEMS];
int itemCount = 0;
int nextID = 1;

// Get text input
string getText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

// Save records in a text file
void saveToFile() {
    ofstream file(FILE_NAME);

    if (!file) {
        cout << "Unable to save records.\n";
        return;
    }

    file << itemCount << '\n';

    for (int i = 0; i < itemCount; i++) {
        file << items[i].id << '\n';
        file << items[i].type << '\n';
        file << items[i].name << '\n';
        file << items[i].category << '\n';
        file << items[i].description << '\n';
        file << items[i].location << '\n';
        file << items[i].date << '\n';
        file << items[i].contact << '\n';
        file << items[i].status << '\n';
    }

    file.close();
}

// Load saved records
void loadFromFile() {
    ifstream file(FILE_NAME);

    if (!file) {
        return;
    }

    file >> itemCount;
    file.ignore(numeric_limits<streamsize>::max(), '\n');

    if (itemCount < 0 || itemCount > MAX_ITEMS) {
        itemCount = 0;
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        file >> items[i].id;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, items[i].type);
        getline(file, items[i].name);
        getline(file, items[i].category);
        getline(file, items[i].description);
        getline(file, items[i].location);
        getline(file, items[i].date);
        getline(file, items[i].contact);
        getline(file, items[i].status);

        if (!file) {
            itemCount = i;
            break;
        }

        if (items[i].id >= nextID) {
            nextID = items[i].id + 1;
        }
    }

    file.close();
}

// Register a lost or found item
void registerItem(string type) {
    if (itemCount >= MAX_ITEMS) {
        cout << "Storage is full.\n";
        return;
    }

    Item newItem;

    newItem.id = nextID++;
    newItem.type = type;

    cout << "\n--- Register " << type << " Item ---\n";

    newItem.name = getText("Enter item name: ");
    newItem.category = getText("Enter category: ");
    newItem.description = getText("Enter description: ");
    newItem.location = getText("Enter location: ");
    newItem.date = getText("Enter date (DD-MM-YYYY): ");

    // Contact is only requested for lost items
    if (type == "Lost") {
        newItem.contact = getText(
            "Enter owner's contact (optional, press Enter to skip): "
        );
    }
    else {
        newItem.contact = "Not Required";
    }

    newItem.status = "Pending";

    items[itemCount] = newItem;
    itemCount++;

    saveToFile();

    cout << "\nItem registered successfully!\n";
    cout << "Report ID: " << newItem.id << endl;

    // Check for possible matches
    if (type == "Found") {
        cout << "\nChecking for possible matches...\n";

        bool matchFound = false;

        for (int i = 0; i < itemCount - 1; i++) {
            if (items[i].type == "Lost" &&
                items[i].status == "Pending" &&
                items[i].name == newItem.name &&
                items[i].category == newItem.category) {

                cout << "\nPossible match found!\n";
                cout << "Lost Report ID: " << items[i].id << endl;
                cout << "Owner Contact: " << items[i].contact << endl;

                matchFound = true;
            }
        }

        if (!matchFound) {
            cout << "No possible matches found yet.\n";
        }
    }
}

// Display one item
void displayItem(int i) {
    cout << "\n-------------------------\n";
    cout << "ID: " << items[i].id << endl;
    cout << "Type: " << items[i].type << endl;
    cout << "Name: " << items[i].name << endl;
    cout << "Category: " << items[i].category << endl;
    cout << "Description: " << items[i].description << endl;
    cout << "Location: " << items[i].location << endl;
    cout << "Date: " << items[i].date << endl;
    cout << "Status: " << items[i].status << endl;
    cout << "-------------------------\n";
}

// Display all records
void displayAllItems() {
    if (itemCount == 0) {
        cout << "No records available.\n";
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        displayItem(i);
    }
}

// Search by item name or category
void searchItems() {
    string search;
    bool found = false;

    search = getText("Enter item name or category: ");

    for (int i = 0; i < itemCount; i++) {
        if (items[i].name.find(search) != string::npos ||
            items[i].category.find(search) != string::npos) {

            displayItem(i);
            found = true;
        }
    }

    if (!found) {
        cout << "No matching records found.\n";
    }
}

// Check report status using ID
void checkReportStatus() {
    int id;
    bool found = false;

    cout << "Enter your report ID: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            cout << "\nReport found!\n";
            cout << "Item: " << items[i].name << endl;
            cout << "Type: " << items[i].type << endl;
            cout << "Current Status: " << items[i].status << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "No report found with this ID.\n";
    }
}

// Update item status after returning it
void updateStatus() {
    int id;
    bool found = false;

    cout << "Enter report ID: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            cout << "Current status: " << items[i].status << endl;

            items[i].status = "Recovered";

            saveToFile();

            cout << "Status updated successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Invalid report ID.\n";
    }
}

// Clear all saved records
void clearData() {
    char confirm;

    cout << "\nWARNING: This will permanently delete all records!\n";
    cout << "Are you sure? (Y/N): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm == 'Y' || confirm == 'y') {
        ofstream file(FILE_NAME);

        if (!file) {
            cout << "Unable to clear data.\n";
            return;
        }

        file.close();

        itemCount = 0;
        nextID = 1;

        cout << "All records cleared successfully!\n";
    }
    else {
        cout << "Operation cancelled. Data is safe.\n";
    }
}

// Main menu
int main() {
    loadFromFile();

    int choice;

    do {
        cout << "\n================================\n";
        cout << " CAMPUS LOST & FOUND SYSTEM\n";
        cout << "================================\n";
        cout << "1. Register Lost Item\n";
        cout << "2. Register Found Item\n";
        cout << "3. View All Items\n";
        cout << "4. Search for an Item\n";
        cout << "5. Check Report Status\n";
        cout << "6. Update Item Status\n";
        cout << "7. Save and Exit\n";
        cout << "8. Clear All Data\n";
        cout << "================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                registerItem("Lost");
                break;

            case 2:
                registerItem("Found");
                break;

            case 3:
                displayAllItems();
                break;

            case 4:
                searchItems();
                break;

            case 5:
                checkReportStatus();
                break;

            case 6:
                updateStatus();
                break;

            case 7:
                saveToFile();
                cout << "Records saved. Goodbye!\n";
                break;

            case 8:
                clearData();
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
