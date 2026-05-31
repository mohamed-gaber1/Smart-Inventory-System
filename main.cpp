#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MaxProducts = 100;

string namesArr[MaxProducts];
double pricesArr[MaxProducts];
int qtyArr[MaxProducts];
int countProducts = 0;

void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int findIndex(const string &name) {
    for (int i = 0; i < countProducts; i++) {
        if (namesArr[i] == name) return i;
    }
    return -1;
}

void displayAll() {
    if (countProducts == 0) {
        cout << "No products available.\n";
        return;
    }

    cout << "Index | Name\t\t| Price\t\t| Quantity\n";
    cout << "-------------------------------------------------\n";
    for (int i = 0; i < countProducts; i++) {
        cout << i + 1 << "    | "
             << namesArr[i] << "\t\t| "
             << pricesArr[i] << "\t\t| "
             << qtyArr[i] << "\n";
    }
}

void addProduct() {
    if (countProducts >= MaxProducts) {
        cout << "Inventory is full.\n";
        return;
    }

    string name;
    double price;
    int quantity;

    clearLine();
    cout << "Enter product name: ";
    getline(cin, name);

    if (findIndex(name) != -1) {
        cout << "Product already exists.\n";
        return;
    }

    cout << "Enter price: ";
    while (!(cin >> price) || price < 0) {
        cout << "Invalid input. Enter valid price: ";
        cin.clear();
        clearLine();
    }

    cout << "Enter quantity: ";
    while (!(cin >> quantity) || quantity < 0) {
        cout << "Invalid input. Enter valid quantity: ";
        cin.clear();
        clearLine();
    }

    namesArr[countProducts] = name;
    pricesArr[countProducts] = price;
    qtyArr[countProducts] = quantity;

    countProducts++;
    cout << "Product added successfully.\n";
}

void deleteProduct() {
    clearLine();
    cout << "Enter product name to delete: ";
    string name;
    getline(cin, name);

    int idx = findIndex(name);
    if (idx == -1) {
        cout << "Product not found.\n";
        return;
    }

    for (int i = idx; i < countProducts - 1; i++) {
        namesArr[i] = namesArr[i + 1];
        pricesArr[i] = pricesArr[i + 1];
        qtyArr[i] = qtyArr[i + 1];
    }

    countProducts--;
    cout << "Product deleted successfully.\n";
}

void editPrice() {
    clearLine();
    cout << "Enter product name to edit price: ";
    string name;
    getline(cin, name);

    int idx = findIndex(name);
    if (idx == -1) {
        cout << "Product not found.\n";
        return;
    }

    double newPrice;
    cout << "Current price: " << pricesArr[idx] << "\n";
    cout << "Enter new price: ";

    while (!(cin >> newPrice) || newPrice < 0) {
        cout << "Invalid input. Enter valid price: ";
        cin.clear();
        clearLine();
    }

    pricesArr[idx] = newPrice;
    cout << "Price updated successfully.\n";
}

void purchaseProduct() {
    clearLine();
    cout << "Enter product name to purchase: ";
    string name;
    getline(cin, name);

    int idx = findIndex(name);
    if (idx == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Available quantity: " << qtyArr[idx] << "\n";
    cout << "Price per unit: " << pricesArr[idx] << "\n";

    int amount;
    cout << "Enter purchase quantity: ";

    while (!(cin >> amount) || amount <= 0) {
        cout << "Invalid input. Enter valid quantity: ";
        cin.clear();
        clearLine();
    }

    if (amount > qtyArr[idx]) {
        cout << "Not enough quantity.\n";
        return;
    }

    qtyArr[idx] -= amount;
    double total = amount * pricesArr[idx];

    cout << "Purchase successful. Total: " << total << "\n";
    cout << "Remaining quantity: " << qtyArr[idx] << "\n";
}

void changeName() {
    clearLine();
    cout << "Enter current product name: ";
    string oldName;
    getline(cin, oldName);

    int idx = findIndex(oldName);
    if (idx == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter new product name: ";
    string newName;
    getline(cin, newName);

    if (findIndex(newName) != -1) {
        cout << "A product with that name already exists.\n";
        return;
    }

    namesArr[idx] = newName;
    cout << "Name changed successfully.\n";
}

int main() {
    cout << "=== Inventory Management System ===\n";

    cout << "Enter initial number of products (0-" << MaxProducts << "): ";
    int n;

    while (!(cin >> n) || n < 0 || n > MaxProducts) {
        cout << "Invalid input. Enter correct value: ";
        cin.clear();
        clearLine();
    }

    countProducts = 0;

    for (int i = 0; i < n; i++) {
        clearLine();
        cout << "\nEnter product " << i + 1 << " details:\n";

        cout << "Name: ";
        getline(cin, namesArr[i]);

        cout << "Price: ";
        while (!(cin >> pricesArr[i]) || pricesArr[i] < 0) {
            cout << "Invalid input. Enter valid price: ";
            cin.clear();
            clearLine();
        }

        cout << "Quantity: ";
        while (!(cin >> qtyArr[i]) || qtyArr[i] < 0) {
            cout << "Invalid input. Enter valid quantity: ";
            cin.clear();
            clearLine();
        }

        countProducts++;
    }

    char again = 'y';

    while (again == 'y' || again == 'Y') {
        cout << "\n========= MENU =========\n";
        cout << "1. Add Product\n";
        cout << "2. Delete Product\n";
        cout << "3. Edit Price\n";
        cout << "4. Purchase Product\n";
        cout << "5. Display All Products\n";
        cout << "6. Change Product Name\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: addProduct(); break;
            case 2: deleteProduct(); break;
            case 3: editPrice(); break;
            case 4: purchaseProduct(); break;
            case 5: displayAll(); break;
            case 6: changeName(); break;
            case 0:
                cout << "Exiting program...\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }

        cout << "\nDo you want another operation? (y/n): ";
        cin >> again;
    }

    cout << "Program ended.\n";
    return 0;
}
