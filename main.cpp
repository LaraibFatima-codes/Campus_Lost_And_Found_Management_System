
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

const int MAX_ITEMS = 100;
const string FILE_NAME = "campus_items.txt";
const string ADMIN_USER = "admin";
const string ADMIN_PASS = "1234";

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
    string claimantName;
    string claimantID;
};

Item items[MAX_ITEMS];
int itemCount = 0;
int nextID = 1;

// Input functions
string getText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

int getNumber(string message) {
    int number;

    while (true) {
        cout << message;

        if (cin >> number) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Invalid input. Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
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
        file << items[i].claimantName << '\n';
        file << items[i].claimantID << '\n';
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
        getline(file, items[i].claimantName);
        getline(file, items[i].claimantID);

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

// Find an item using its ID
int findItem(int id) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            return i;
        }
    }

    return -1;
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
    newItem.location = getText("Enter campus location: ");
    newItem.date = getText("Enter date (DD-MM-YYYY): ");

    if (type == "Lost") {
        newItem.contact = getText("Enter contact information: ");
    }
    else {
        newItem.contact = "Not Required";
    }

    newItem.status = "Pending";
    newItem.claimantName = "None";
    newItem.claimantID = "None";

    items[itemCount] = newItem;
    itemCount++;

    saveToFile();

    cout << "\nItem registered successfully!\n";
    cout << "Your Report ID is: " << newItem.id << endl;

    // Check for possible matches
    if (type == "Found") {
        bool matchFound = false;

        cout << "\nChecking for possible matches...\n";

        for (int i = 0; i < itemCount - 1; i++) {
            if (items[i].type == "Lost" &&
                items[i].status == "Pending" &&
                items[i].name == newItem.name &&
                items[i].category == newItem.category) {

                cout << "\nPossible match found!\n";
                cout << "Lost Report ID: " << items[i].id << endl;
                matchFound = true;
            }
        }

        if (!matchFound) {
            cout << "No possible matches found.\n";
        }
    }
}

// Display one item
void displayItem(int i) {
    cout << "\n----------------------------\n";
    cout << "Report ID: " << items[i].id << endl;
    cout << "Type: " << items[i].type << endl;
    cout << "Name: " << items[i].name << endl;
    cout << "Category: " << items[i].category << endl;
    cout << "Description: " << items[i].description << endl;
    cout << "Location: " << items[i].location << endl;
    cout << "Date: " << items[i].date << endl;
    cout << "Status: " << items[i].status << endl;

    if (items[i].status == "Claim Requested") {
        cout << "Claimant: " << items[i].claimantName << endl;
    }

    cout << "----------------------------\n";
}

// Display all items
void displayAllItems() {
    if (itemCount == 0) {
        cout << "No records available.\n";
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        displayItem(i);
    }
}

// Display lost items only
void displayLostItems() {
    bool found = false;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == "Lost") {
            displayItem(i);
            found = true;
        }
    }

    if (!found) {
        cout << "No lost items reported.\n";
    }
}

// Display found items only
void displayFoundItems() {
    bool found = false;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == "Found") {
            displayItem(i);
            found = true;
        }
    }

    if (!found) {
        cout << "No found items reported.\n";
    }
}

// Search by name or category
void searchItems() {
    string search = getText("Enter item name or category: ");
    bool found = false;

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

// Search items by campus location
void searchByLocation() {
    string location = getText("Enter campus location: ");
    bool found = false;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].location.find(location) != string::npos) {
            displayItem(i);
            found = true;
        }
    }

    if (!found) {
        cout << "No items found at this location.\n";
    }
}

// Check report status
void checkReportStatus() {
    int id = getNumber("Enter your report ID: ");

    int index = findItem(id);

    if (index == -1) {
        cout << "No report found with this ID.\n";
        return;
    }

    cout << "\nReport found!\n";
    displayItem(index);
}

// Update item information
void updateItem() {
    int id = getNumber("Enter report ID to update: ");

    int index = findItem(id);

    if (index == -1) {
        cout << "Invalid report ID.\n";
        return;
    }

    cout << "\nEnter new information:\n";

    items[index].name = getText("New item name: ");
    items[index].category = getText("New category: ");
    items[index].description = getText("New description: ");
    items[index].location = getText("New location: ");
    items[index].date = getText("New date: ");

    saveToFile();

    cout << "Item details updated successfully!\n";
}

// Delete an individual record
void deleteItem() {
    int id = getNumber("Enter report ID to delete: ");

    int index = findItem(id);

    if (index == -1) {
        cout << "Invalid report ID.\n";
        return;
    }

    char confirm;

    cout << "Are you sure you want to delete this record? (Y/N): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm == 'Y' || confirm == 'y') {

        for (int i = index; i < itemCount - 1; i++) {
            items[i] = items[i + 1];
        }

        itemCount--;

        saveToFile();

        cout << "Record deleted successfully!\n";
    }
    else {
        cout << "Deletion cancelled.\n";
    }
}

// Submit a claim request
void claimRequest() {
    int id = getNumber("Enter found item report ID: ");

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    if (items[index].type != "Found") {
        cout << "You can only claim a found item.\n";
        return;
    }

    if (items[index].status != "Pending") {
        cout << "This item is not available for a new claim.\n";
        return;
    }

    cout << "\n--- Claim Request ---\n";

    items[index].claimantName = getText("Enter your full name: ");
    items[index].claimantID = getText("Enter your student ID: ");

    items[index].status = "Claim Requested";

    saveToFile();

    cout << "\nClaim request submitted successfully!\n";
    cout << "Please wait for admin verification.\n";
}

// Admin login
bool adminLogin() {
    cout << "\n--- Admin Login ---\n";

    string username = getText("Username: ");
    string password = getText("Password: ");

    if (username == ADMIN_USER && password == ADMIN_PASS) {
        cout << "\nLogin successful!\n";
        return true;
    }

    cout << "Incorrect username or password.\n";
    return false;
}

// Verify claim requests
void verifyClaims() {
    bool found = false;

    for (int i = 0; i < itemCount; i++) {

        if (items[i].status == "Claim Requested") {

            found = true;

            cout << "\n--- Claim Request ---\n";
            displayItem(i);

            cout << "Student ID: " << items[i].claimantID << endl;

            char choice;

            cout << "Approve or reject? (A/R): ";
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 'A' || choice == 'a') {
                items[i].status = "Recovered";
                cout << "Claim approved. Item marked as recovered.\n";
            }
            else if (choice == 'R' || choice == 'r') {
                items[i].status = "Pending";
                items[i].claimantName = "None";
                items[i].claimantID = "None";
                cout << "Claim rejected.\n";
            }
            else {
                cout << "Invalid choice. Request left unchanged.\n";
            }

            saveToFile();
        }
    }

    if (!found) {
        cout << "No pending claim requests.\n";
    }
}

// Admin can change an item's status
void updateStatus() {
    int id = getNumber("Enter report ID: ");

    int index = findItem(id);

    if (index == -1) {
        cout << "Invalid report ID.\n";
        return;
    }

    cout << "\n1. Pending\n";
    cout << "2. Recovered\n";

    int choice = getNumber("Select new status: ");

    if (choice == 1) {
        items[index].status = "Pending";
    }
    else if (choice == 2) {
        items[index].status = "Recovered";
    }
    else {
        cout << "Invalid choice.\n";
        return;
    }

    saveToFile();

    cout << "Status updated successfully!\n";
}

// Sort items alphabetically by name
void sortItems() {
    for (int i = 0; i < itemCount - 1; i++) {

        for (int j = 0; j < itemCount - i - 1; j++) {

            if (items[j].name > items[j + 1].name) {

                Item temp = items[j];

                items[j] = items[j + 1];

                items[j + 1] = temp;
            }
        }
    }

    saveToFile();

    cout << "Items sorted alphabetically!\n";
    displayAllItems();
}

// Display admin statistics
void adminStatistics() {
    int lost = 0;
    int found = 0;
    int recovered = 0;
    int pending = 0;
    int claims = 0;

    for (int i = 0; i < itemCount; i++) {

        if (items[i].type == "Lost") {
            lost++;
        }

        if (items[i].type == "Found") {
            found++;
        }

        if (items[i].status == "Recovered") {
            recovered++;
        }

        if (items[i].status == "Pending") {
            pending++;
        }

        if (items[i].status == "Claim Requested") {
            claims++;
        }
    }

    cout << "\n======= SYSTEM STATISTICS =======\n";
    cout << "Total Records: " << itemCount << endl;
    cout << "Lost Items: " << lost << endl;
    cout << "Found Items: " << found << endl;
    cout << "Recovered Items: " << recovered << endl;
    cout << "Pending Items: " << pending << endl;
    cout << "Pending Claims: " << claims << endl;
    cout << "================================\n";
}

// Admin panel
void adminPanel() {
    if (!adminLogin()) {
        return;
    }

    int choice;

    do {
        cout << "\n======= ADMIN PANEL =======\n";
        cout << "1. View All Records\n";
        cout << "2. Verify Claim Requests\n";
        cout << "3. Update Item Status\n";
        cout << "4. Delete Item Record\n";
        cout << "5. View Statistics\n";
        cout << "6. Exit Admin Panel\n";
        cout << "===========================\n";

        choice = getNumber("Enter choice: ");

        switch (choice) {

            case 1:
                displayAllItems();
                break;

            case 2:
                verifyClaims();
                break;

            case 3:
                updateStatus();
                break;

            case 4:
                deleteItem();
                break;

            case 5:
                adminStatistics();
                break;

            case 6:
                cout << "Leaving admin panel.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 6);
}

// Clear all records
void clearData() {
    char confirm;

    cout << "\nWARNING: All records will be deleted!\n";
    cout << "Are you sure? (Y/N): ";

    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm == 'Y' || confirm == 'y') {

        ofstream file(FILE_NAME);

        if (!file) {
            cout << "Unable to clear data.\n";
            return;
        }

        file << 0 << '\n';
        file.close();

        itemCount = 0;
        nextID = 1;

        cout << "All records cleared successfully!\n";
    }
    else {
        cout << "Operation cancelled.\n";
    }
}

// Main menu
int main() {

    loadFromFile();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "   CAMPUS LOST & FOUND MANAGEMENT\n";
        cout << "====================================\n";

        cout << "1. Register Lost Item\n";
        cout << "2. Register Found Item\n";
        cout << "3. View All Items\n";
        cout << "4. View Lost Items\n";
        cout << "5. View Found Items\n";
        cout << "6. Search by Name or Category\n";
        cout << "7. Search by Location\n";
        cout << "8. Check Report Status\n";
        cout << "9. Update Item Details\n";
        cout << "10. Submit Claim Request\n";
        cout << "11. Sort Items by Name\n";
        cout << "12. Admin Panel\n";
        cout << "13. Clear All Data\n";
        cout << "14. Save and Exit\n";

        cout << "====================================\n";

        choice = getNumber("Enter your choice: ");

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
                displayLostItems();
                break;

            case 5:
                displayFoundItems();
                break;

            case 6:
                searchItems();
                break;

            case 7:
                searchByLocation();
                break;

            case 8:
                checkReportStatus();
                break;

            case 9:
                updateItem();
                break;

            case 10:
                claimRequest();
                break;

            case 11:
                sortItems();
                break;

            case 12:
                adminPanel();
                break;

            case 13:
                clearData();
                break;

            case 14:
                saveToFile();
                cout << "Records saved. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 14);

    return 0;
}
