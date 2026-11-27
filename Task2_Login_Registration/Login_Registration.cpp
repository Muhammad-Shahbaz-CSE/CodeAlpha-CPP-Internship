
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

unsigned long passwordHash(const string &password, unsigned long salt) {
    unsigned long hash = 2166136261UL;
    unsigned int i;

    for (i = 0; i < password.length(); i++) {
        hash ^= (unsigned char)password[i];
        hash *= 16777619UL;
    }

    hash ^= salt;
    hash *= 16777619UL;

    return hash;
}

int usernameExists(string username) {
    ifstream file("users.txt");

    string savedUser;
    unsigned long savedSalt, savedHash;

    while (file >> savedUser >> savedSalt >> savedHash) {
        if (savedUser == username) {
            file.close();
            return 1;
        }
    }

    file.close();
    return 0;
}

void registerUser() {
    string username, password;

    cout << "\n===== REGISTRATION =====" << endl;

    cout << "Create username: ";
    cin >> username;

    if (username.length() < 3) {
        cout << "Username must have at least 3 characters." << endl;
        return;
    }

    if (usernameExists(username)) {
        cout << "Username already exists." << endl;
        return;
    }

    cout << "Create password: ";
    cin >> password;

    if (password.length() < 4) {
        cout << "Password must have at least 4 characters." << endl;
        return;
    }

    unsigned long salt = (unsigned long)time(0) + (unsigned long)rand();
    unsigned long hash = passwordHash(password, salt);

    ofstream file("users.txt", ios::app);

    if (!file) {
        cout << "Unable to open file." << endl;
        return;
    }

    file << username << " " << salt << " " << hash << endl;
    file.close();

    cout << "Registration successful!" << endl;
}

void loginUser() {
    string username, password, savedUser;
    unsigned long savedSalt, savedHash;

    cout << "\n===== LOGIN =====" << endl;

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");

    if (!file) {
        cout << "No registered users found. Register first." << endl;
        return;
    }

    while (file >> savedUser >> savedSalt >> savedHash) {
        if (savedUser == username) {
            file.close();

            if (passwordHash(password, savedSalt) == savedHash) {
                cout << "Login successful. Welcome " << username << "!" << endl;
            } else {
                cout << "Incorrect password." << endl;
            }

            return;
        }
    }

    file.close();
    cout << "Username not found." << endl;
}

int main() {
    int choice;

    srand((unsigned int)time(0));

    do {
        cout << "\n===== LOGIN AND REGISTRATION SYSTEM =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            registerUser();
        }
        else if (choice == 2) {
            loginUser();
        }
        else if (choice == 3) {
            cout << "Program closed." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 3);

    return 0;
}
