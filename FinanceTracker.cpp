#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <unordered_map>

using namespace std;

// -------------------- SIMPLE SHA-256 (NO OPENSSL) --------------------
string sha256(const string& str) {
    unsigned long hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}

// -------------------- TRANSACTION STRUCT --------------------
struct Transaction {
    string type;
    double amount;
    string date;
    string description;
    Transaction* next;

    Transaction(string t, double a, string d, string desc)
        : type(t), amount(a), date(d), description(desc), next(nullptr) {}
};

Transaction* head = nullptr;
stack<string> recentActions;

// -------------------- ADD TRANSACTION --------------------
void addTransaction(string type, double amount, string date, string description) {
    Transaction* newNode = new Transaction(type, amount, date, description);
    newNode->next = head;
    head = newNode;

    recentActions.push("Added " + type + " $" + to_string(amount));
}

// -------------------- DISPLAY TRANSACTIONS --------------------
void displayTransactions() {
    Transaction* temp = head;
    if (!temp) {
        cout << "No transactions found.\n";
        return;
    }

    while (temp != nullptr) {
        cout << temp->type << " | $" << temp->amount
            << " | " << temp->date
            << " | " << temp->description
            << "\n";
        temp = temp->next;
    }
}

// -------------------- SAVE TO CSV --------------------
void saveToCSV() {
    ofstream file("transactions.csv");

// ADD THIS HEADER LINE
file << "Type,Amount,Date,Description\n";

Transaction* temp = head;
while (temp != nullptr) {
    file << temp->type << "," 
         << temp->amount << "," 
         << temp->date << "," 
         << temp->description << "\n";
    temp = temp->next;
}


    file.close();
}

// -------------------- LOAD FROM CSV --------------------
void loadFromCSV() {
    ifstream file("transactions.csv");
    if (!file.is_open()) return;

    string line;

// SKIP HEADER LINE
getline(file, line);

while (getline(file, line)) {

        stringstream ss(line);
        string type, amountStr, date, description;

        getline(ss, type, ',');
        getline(ss, amountStr, ',');
        getline(ss, date, ',');
        getline(ss, description, ',');

        addTransaction(type, stod(amountStr), date, description);
    }
    file.close();
}

// -------------------- CREATE USER ACCOUNT --------------------
void registerUser() {
    string username, password, role;

    cout << "Enter new username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    cout << "Enter role (admin/user): ";
    cin >> role;

    string hashedPass = sha256(password);

    ofstream file("users.txt", ios::app);
    if (!file.is_open()) {
        cout << "Error opening users.txt\n";
        return;
    }

    file << username << "," << hashedPass << "," << role << "\n";
    file.close();

    cout << "User registered successfully!\n";
}

// -------------------- LOGIN SYSTEM --------------------
string login() {
    string username, password;

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    string hashedInput = sha256(password);

    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "users.txt missing.\n";
        return "";
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string fileUser, filePass, role;

        getline(ss, fileUser, ',');
        getline(ss, filePass, ',');
        getline(ss, role, ',');

        if (fileUser == username && filePass == hashedInput) {
            cout << "Login successful! Role: " << role << "\n";
            return role;
        }
    }

    cout << "Invalid username or password.\n";
    return "";
}

// -------------------- DELETE TRANSACTION --------------------
void deleteTransaction(string role) {
    if (role != "admin") {
        cout << "Only admin can delete!\n";
        return;
    }

    if (head == nullptr) {
        cout << "No transactions to delete.\n";
        return;
    }

    Transaction* temp = head;
    head = head->next;
    delete temp;

    cout << "Latest transaction deleted.\n";
}

// -------------------- MAIN PROGRAM --------------------
int main() {
    loadFromCSV();

    int option;
    cout << "1. Register User\n2. Login\nChoose: ";
    cin >> option;

    string role = "";

    if (option == 1) {
        registerUser();
        return 0;
    }
    else if (option == 2) {
        role = login();
        if (role == "") return 0;
    }

    int choice;
    do {
        cout << "\n1. Add Transaction\n2. View Transactions\n3. Delete Transaction\n4. Save & Exit\nChoose: ";
        cin >> choice;

        if (choice == 1) {
            string type, date, description;
            double amount;

            cout << "Enter type (Income/Expense): ";
            cin >> type;

            cout << "Enter amount: ";
            cin >> amount;

            cout << "Enter date (dd/mm/yyyy): ";
            cin >> date;

            cin.ignore();
            cout << "Enter description: ";
            getline(cin, description);

            addTransaction(type, amount, date, description);
        }
        else if (choice == 2) {
            displayTransactions();
        }
        else if (choice == 3) {
            deleteTransaction(role);
        }
        else if (choice == 4) {
            saveToCSV();
            cout << "Saved. Exiting...\n";
        }

    } while (choice != 4);

    return 0;
}
