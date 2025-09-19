#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <conio.h>
#include <limits>

using namespace std;

struct BankAccount {
    int accountNumber;
    string accountHolderName;
    double balance;
    string username;
    string pin;  // Store the PIN as a string
};

vector<BankAccount> accounts;
BankAccount* loggedInAccount = nullptr;
bool isRunning = true;

void createAccount();
bool login();
void logout();
void deposit();
void withdraw();
void displayAccount();
void transferMoney();
void saveToFile();
void loadFromFile();

// Helper function to trim leading and trailing whitespace
string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    size_t last = str.find_last_not_of(' ');

    if (first == string::npos || last == string::npos)
        return ""; // No non-space characters found

    return str.substr(first, last - first + 1);
}

// Function to securely input PIN code (hidden input)
string getPIN() {
    string pin;
    char ch;
    while (true) {
        ch = _getch(); // _getch() is from <conio.h> and reads a single character without displaying it
        if (ch == '\r') {  // Enter key pressed
            break;
        }
        else if (ch == '\b') {  // Backspace
            if (pin.length() > 0) {
                pin.pop_back();
                cout << "\b \b";  // Erase last character
            }
        }
        else if (isdigit(ch)) {  // Allow only digits
            pin.push_back(ch);
            cout << "*";  // Display asterisk instead of actual digit
        }
    }
    cout << endl;
    return pin;
}

int main() {
    loadFromFile();
    int choice;

    while (isRunning) {
        if (loggedInAccount == nullptr) {
            cout << "\n--- Bank Account system ---\n";
            cout << "1. Create a new account\n";
            cout << "2. Login\n";
            cout << "3. Exit\n";

            // Input validation for main menu choice
            while (true) {
                cout << "Enter your choice: ";
                cin >> choice;
                if (cin.fail()) {
                    cin.clear();  // Clear the error flag
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
                    cout << "Invalid input! Please enter a valid number: ";
                }
                else {
                    break;  // Exit the loop if input is valid
                }
            }

            switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                if (login() == true) {
                    cout << "Login successful\n";
                }
                else {
                    cout << "Invalid username or PIN!\n";
                }
                break;
            case 3:
                saveToFile();
                cout << "Exiting...";
                isRunning = false;
                break;
            default:
                cout << "Invalid choice! Try again.\n";
                break;
            }
        }
        else {
            cout << "\n--- Welcome, " << loggedInAccount->accountHolderName << " ---\n";
            cout << "1. Deposit\n";
            cout << "2. Withdraw\n";
            cout << "3. Transfer Money\n";
            cout << "4. Display Account Details\n";
            cout << "5. Logout\n";
            cout << "6. Exit\n";

            // Input validation for sub-menu choices
            while (true) {
                cout << "Enter your choice: ";
                cin >> choice;
                if (cin.fail()) {
                    cin.clear();  // Clear the error flag
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
                    cout << "Invalid input! Please enter a valid number: ";
                }
                else {
                    break;  // Exit the loop if input is valid
                }
            }

            switch (choice) {
            case 1:
                deposit();
                break;
            case 2:
                withdraw();
                break;
            case 3:
                transferMoney();
                break;
            case 4:
                displayAccount();
                break;
            case 5:
                logout();
                break;
            case 6:
                saveToFile();
                cout << "Exiting...";
                isRunning = false;
                break;
            default:
                cout << "Invalid choice! Try again.\n";
                break;
            }
        }
    }
}

void createAccount() {
    BankAccount newAccount;
    newAccount.accountNumber = accounts.size() + 1;

    cout << "Enter Account Holder Name: ";
    cin.ignore();
    getline(cin, newAccount.accountHolderName);

    cout << "Choose a Username: ";
    cin >> newAccount.username;

    for (const auto& account : accounts) {
        if (account.username == newAccount.username) {
            cout << "Username already exists. Try a different one.\n";
            return;
        }
    }

    // Input and store PIN securely
    cout << "Set a 4-digit PIN: ";
    newAccount.pin = getPIN();

    cout << "Enter Initial Balance: ";
    double balance;
    while (true) {
        cin >> balance;
        if (cin.fail() || balance < 0) {
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore the invalid input
            cout << "Invalid input! Please enter a valid balance amount: ";
        }
        else {
            break;  // Exit the loop if input is valid
        }
    }

    newAccount.balance = balance;
    accounts.push_back(newAccount);
    cout << "Account Created successfully! Account Number: " << newAccount.accountNumber << endl;
}

bool login() {
    string username, pin;
    cout << "Enter Username: ";
    cin >> username;

    // Check for matching username and PIN
    for (auto& account : accounts) {
        if (trim(account.username) == trim(username)) {
            cout << "Enter PIN: ";
            pin = getPIN();

            if (account.pin == pin) {
                loggedInAccount = &account;
                return true;
            }
            else {
                cout << "Invalid PIN!\n";
                return false;
            }
        }
    }
    return false;
}

void logout() {
    loggedInAccount = nullptr;
    cout << "Logged out successfully.\n";
}

void deposit() {
    double amount;
    while (true) {
        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (cin.fail() || amount < 0) {
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input! Please enter a valid deposit amount: ";
        }
        else {
            break;  // Exit the loop if input is valid
        }
    }

    if (loggedInAccount) {
        loggedInAccount->balance += amount;
        cout << "Deposit Successful! New Balance: " << loggedInAccount->balance << endl;
    }
    else {
        cout << "No account is logged in.\n";
    }
}

void withdraw() {
    double amount;
    while (true) {
        cout << "Enter withdrawal amount: ";
        cin >> amount;

        if (cin.fail() || amount < 0) {
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input! Please enter a valid withdrawal amount: ";
        }
        else {
            break;  // Exit the loop if input is valid
        }
    }

    if (loggedInAccount) {
        if (loggedInAccount->balance >= amount) {
            loggedInAccount->balance -= amount;
            cout << "Withdrawal Successful! Remaining Balance: " << loggedInAccount->balance << endl;
        }
        else {
            cout << "Insufficient Balance!\n";
        }
    }
    else {
        cout << "No account is logged in.\n";
    }
}

void transferMoney() {
    int accountNumber;
    double amount;

    while (true) {
        cout << "Enter recipient account number: ";
        cin >> accountNumber;
        if (cin.fail() || accountNumber <= 0) {
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input! Please enter a valid account number: ";
        }
        else {
            break;  // Exit the loop if input is valid
        }
    }

    // Find the recipient account
    BankAccount* recipientAccount = nullptr;
    for (auto& account : accounts) {
        if (account.accountNumber == accountNumber) {
            recipientAccount = &account;
            break;
        }
    }

    if (recipientAccount == nullptr) {
        cout << "Recipient account not found.\n";
        return;
    }

    while (true) {
        cout << "Enter transfer amount: ";
        cin >> amount;

        if (cin.fail() || amount < 0) {
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input! Please enter a valid transfer amount: ";
        }
        else {
            break;  // Exit the loop if input is valid
        }
    }

    if (loggedInAccount->balance >= amount) {
        loggedInAccount->balance -= amount;
        recipientAccount->balance += amount;
        cout << "Transfer Successful! New Balance: " << loggedInAccount->balance << endl;
    }
    else {
        cout << "Insufficient Balance for transfer.\n";
    }
}

void displayAccount() {
    if (loggedInAccount) {
        cout << "Account Number: " << loggedInAccount->accountNumber << endl;
        cout << "Account Holder: " << loggedInAccount->accountHolderName << endl;
        cout << "Username: " << loggedInAccount->username << endl;
        cout << "Balance: " << loggedInAccount->balance << endl;
    }
    else {
        cout << "No account is logged in.\n";
    }
}

void saveToFile() {
    ofstream file("accounts.txt");
    if (!file) {
        cout << "Error saving data to file!\n";
        return;
    }

    for (const auto& account : accounts) {
        // Write account details, using semicolons as delimiters
        file << account.accountNumber << " "
            << account.accountHolderName << ";"  // Use semicolon to separate multi-word name
            << account.username << " "
            << account.pin << " "  // Save the PIN
            << account.balance << endl;
    }

    file.close();
    cout << "Data saved successfully!\n";
}

void loadFromFile() {
    ifstream file("accounts.txt");
    if (!file) {
        cout << "No existing data found.\n";
        return;
    }

    accounts.clear();  // Clear the vector to avoid duplicate data
    string line;

    // Read each line from the file
    while (getline(file, line)) {
        BankAccount account;
        stringstream ss(line);

        // Read the account details using a fixed format
        ss >> account.accountNumber;

        // Get the account holder name (handle spaces)
        getline(ss, account.accountHolderName, ';');  // Using semicolon as the delimiter for multi-word name

        ss >> account.username;
        ss >> account.pin;  // Read PIN
        ss >> account.balance;

        // Trim all fields to remove any unwanted spaces
        account.accountHolderName = trim(account.accountHolderName);
        account.username = trim(account.username);
        account.pin = trim(account.pin);

        accounts.push_back(account);
    }

    file.close();
    cout << "Data loaded successfully!\n";
}
