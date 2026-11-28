
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>
#include <cstdlib>
using namespace std;

class Customer {
public:
    int customerID;
    string name, phone;

    Customer() {
        customerID = 0;
    }

    Customer(int id, string n, string p) {
        customerID = id;
        name = n;
        phone = p;
    }
};

class Account {
public:
    int accountID, customerID;
    double balance;

    Account() {
        accountID = 0;
        customerID = 0;
        balance = 0;
    }

    Account(int id, int cid, double b) {
        accountID = id;
        customerID = cid;
        balance = b;
    }
};

class Transaction {
public:
    int accountID;
    string type, details, date;
    double amount;

    Transaction() {
        accountID = 0;
        amount = 0;
    }

    Transaction(int id, string t, double a, string d, string dt) {
        accountID = id;
        type = t;
        amount = a;
        details = d;
        date = dt;
    }
};

vector<Customer> customers;
vector<Account> accounts;
vector<Transaction> transactions;

int findCustomer(int id) {
    int i;

    for (i = 0; i < (int)customers.size(); i++) {
        if (customers[i].customerID == id)
            return i;
    }

    return -1;
}

int findAccount(int id) {
    int i;

    for (i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i].accountID == id)
            return i;
    }

    return -1;
}

string intToString(int number) {
    char buffer[30];
    sprintf(buffer, "%d", number);
    return string(buffer);
}

string currentDate() {
    time_t now = time(0);
    tm *local = localtime(&now);

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", local);

    return string(buffer);
}

void saveData() {
    int i;

    ofstream customerFile("customers.txt");

    for (i = 0; i < (int)customers.size(); i++) {
        customerFile << customers[i].customerID << "|"
                     << customers[i].name << "|"
                     << customers[i].phone << endl;
    }

    customerFile.close();

    ofstream accountFile("accounts.txt");

    for (i = 0; i < (int)accounts.size(); i++) {
        accountFile << accounts[i].accountID << "|"
                    << accounts[i].customerID << "|"
                    << setprecision(15) << accounts[i].balance << endl;
    }

    accountFile.close();

    ofstream transactionFile("transactions.txt");

    for (i = 0; i < (int)transactions.size(); i++) {
        transactionFile << transactions[i].accountID << "|"
                        << transactions[i].type << "|"
                        << setprecision(15) << transactions[i].amount << "|"
                        << transactions[i].details << "|"
                        << transactions[i].date << endl;
    }

    transactionFile.close();
}

void loadData() {
    string line;
    int p1, p2, p3, p4;

    ifstream customerFile("customers.txt");

    while (getline(customerFile, line)) {
        if (line.empty()) continue;

        p1 = (int)line.find('|');
        p2 = (int)line.find('|', p1 + 1);

        if (p1 < 0 || p2 < 0) continue;

        int id = atoi(line.substr(0, p1).c_str());
        string name = line.substr(p1 + 1, p2 - p1 - 1);
        string phone = line.substr(p2 + 1);

        customers.push_back(Customer(id, name, phone));
    }

    customerFile.close();

    ifstream accountFile("accounts.txt");

    while (getline(accountFile, line)) {
        if (line.empty()) continue;

        p1 = (int)line.find('|');
        p2 = (int)line.find('|', p1 + 1);

        if (p1 < 0 || p2 < 0) continue;

        int id = atoi(line.substr(0, p1).c_str());
        int cid = atoi(line.substr(p1 + 1, p2 - p1 - 1).c_str());
        double balance = atof(line.substr(p2 + 1).c_str());

        accounts.push_back(Account(id, cid, balance));
    }

    accountFile.close();

    ifstream transactionFile("transactions.txt");

    while (getline(transactionFile, line)) {
        if (line.empty()) continue;

        p1 = (int)line.find('|');
        p2 = (int)line.find('|', p1 + 1);
        p3 = (int)line.find('|', p2 + 1);
        p4 = (int)line.find('|', p3 + 1);

        if (p1 < 0 || p2 < 0 || p3 < 0 || p4 < 0) continue;

        int id = atoi(line.substr(0, p1).c_str());
        string type = line.substr(p1 + 1, p2 - p1 - 1);
        double amount = atof(line.substr(p2 + 1, p3 - p2 - 1).c_str());
        string details = line.substr(p3 + 1, p4 - p3 - 1);
        string date = line.substr(p4 + 1);

        transactions.push_back(Transaction(id, type, amount, details, date));
    }

    transactionFile.close();
}

void addTransaction(int id, string type, double amount, string details) {
    transactions.push_back(
        Transaction(id, type, amount, details, currentDate())
    );

    saveData();
}

void createCustomer() {
    int id;
    string name, phone;

    cout << "Enter customer ID: ";
    cin >> id;

    if (findCustomer(id) != -1) {
        cout << "Customer ID already exists." << endl;
        return;
    }

    cout << "Enter customer name (use underscore for spaces): ";
    cin >> name;

    cout << "Enter phone number: ";
    cin >> phone;

    customers.push_back(Customer(id, name, phone));

    saveData();

    cout << "Customer created successfully." << endl;
}

void createAccount() {
    int id, customerID;
    double openingBalance;

    cout << "Enter account ID: ";
    cin >> id;

    if (findAccount(id) != -1) {
        cout << "Account ID already exists." << endl;
        return;
    }

    cout << "Enter customer ID: ";
    cin >> customerID;

    if (findCustomer(customerID) == -1) {
        cout << "Customer not found." << endl;
        return;
    }

    cout << "Enter opening balance: ";
    cin >> openingBalance;

    if (openingBalance < 0) {
        cout << "Invalid opening balance." << endl;
        return;
    }

    accounts.push_back(Account(id, customerID, openingBalance));

    if (openingBalance > 0)
        addTransaction(id, "Opening", openingBalance, "Initial deposit");
    else
        saveData();

    cout << "Account created successfully." << endl;
}

void depositMoney() {
    int id, index;
    double amount;

    cout << "Enter account ID: ";
    cin >> id;

    index = findAccount(id);

    if (index == -1) {
        cout << "Account not found." << endl;
        return;
    }

    cout << "Enter deposit amount: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Amount must be greater than zero." << endl;
        return;
    }

    accounts[index].balance += amount;

    addTransaction(id, "Deposit", amount, "Cash deposit");

    cout << "Deposit successful." << endl;
    cout << "New balance: " << accounts[index].balance << endl;
}

void withdrawMoney() {
    int id, index;
    double amount;

    cout << "Enter account ID: ";
    cin >> id;

    index = findAccount(id);

    if (index == -1) {
        cout << "Account not found." << endl;
        return;
    }

    cout << "Enter withdrawal amount: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Amount must be greater than zero." << endl;
        return;
    }

    if (amount > accounts[index].balance) {
        cout << "Insufficient balance." << endl;
        return;
    }

    accounts[index].balance -= amount;

    addTransaction(id, "Withdraw", amount, "Cash withdrawal");

    cout << "Withdrawal successful." << endl;
    cout << "New balance: " << accounts[index].balance << endl;
}

void transferMoney() {
    int fromID, toID, fromIndex, toIndex;
    double amount;

    cout << "Enter sender account ID: ";
    cin >> fromID;

    cout << "Enter receiver account ID: ";
    cin >> toID;

    fromIndex = findAccount(fromID);
    toIndex = findAccount(toID);

    if (fromIndex == -1 || toIndex == -1) {
        cout << "Account not found." << endl;
        return;
    }

    if (fromID == toID) {
        cout << "Cannot transfer to the same account." << endl;
        return;
    }

    cout << "Enter transfer amount: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount." << endl;
        return;
    }

    if (amount > accounts[fromIndex].balance) {
        cout << "Insufficient balance." << endl;
        return;
    }

    accounts[fromIndex].balance -= amount;
    accounts[toIndex].balance += amount;

    addTransaction(fromID, "Transfer Out", amount,
                   "Sent to account " + intToString(toID));

    addTransaction(toID, "Transfer In", amount,
                   "Received from account " + intToString(fromID));

    cout << "Transfer successful." << endl;
}

void showAccount() {
    int id, index, customerIndex;

    cout << "Enter account ID: ";
    cin >> id;

    index = findAccount(id);

    if (index == -1) {
        cout << "Account not found." << endl;
        return;
    }

    customerIndex = findCustomer(accounts[index].customerID);

    cout << "\n===== ACCOUNT INFORMATION =====" << endl;
    cout << "Account ID: " << accounts[index].accountID << endl;

    if (customerIndex != -1) {
        cout << "Customer Name: " << customers[customerIndex].name << endl;
        cout << "Phone: " << customers[customerIndex].phone << endl;
    }

    cout << "Balance: " << fixed << setprecision(2)
         << accounts[index].balance << endl;
}

void showTransactions() {
    int id, i, found = 0;

    cout << "Enter account ID: ";
    cin >> id;

    if (findAccount(id) == -1) {
        cout << "Account not found." << endl;
        return;
    }

    cout << "\n===== TRANSACTION HISTORY =====" << endl;

    for (i = 0; i < (int)transactions.size(); i++) {
        if (transactions[i].accountID == id) {
            cout << "Type: " << transactions[i].type
                 << " | Amount: " << fixed << setprecision(2)
                 << transactions[i].amount
                 << " | Details: " << transactions[i].details
                 << " | Date: " << transactions[i].date << endl;

            found = 1;
        }
    }

    if (found == 0)
        cout << "No transactions found." << endl;
}

int main() {
    int choice;

    loadData();

    do {
        cout << "\n========== BANKING SYSTEM ==========" << endl;
        cout << "1. Create Customer" << endl;
        cout << "2. Create Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Transfer Money" << endl;
        cout << "6. Show Account Information" << endl;
        cout << "7. Show Transaction History" << endl;
        cout << "8. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createCustomer();
                break;

            case 2:
                createAccount();
                break;

            case 3:
                depositMoney();
                break;

            case 4:
                withdrawMoney();
                break;

            case 5:
                transferMoney();
                break;

            case 6:
                showAccount();
                break;

            case 7:
                showTransactions();
                break;

            case 8:
                saveData();
                cout << "Data saved. Program closed." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 8);

    return 0;
}
