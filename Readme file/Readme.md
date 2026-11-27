
# CodeAlpha-CPP-Internship

This repository contains three C++ console-based projects.

## 1. CGPA Calculator

File: `CGPA_Calculator.cpp`

Features:
- Takes the number of courses.
- Takes course name, grade point and credit hours.
- Calculates total credit hours.
- Calculates total weighted grade points.
- Calculates semester GPA.
- Calculates overall CGPA using previous semester record.

## 2. Login and Registration System

File: `Login_Registration.cpp`

Features:
- User registration.
- Username validation.
- Duplicate username checking.
- Password validation.
- Login verification.
- Saves user records in `users.txt`.

Note: The password hashing method is for educational demonstration only, not real-world account security.

## 3. Banking System

File: `Banking_System.cpp`

Features:
- Create customers.
- Create bank accounts.
- Deposit money.
- Withdraw money.
- Transfer money between accounts.
- Display account information.
- Display transaction history.
- Saves records in text files.

Data files:
- `customers.txt`
- `accounts.txt`
- `transactions.txt`

## Requirements

- Windows
- Visual Studio Code
- C++ compiler (g++)

## How to Compile and Run

Open the project folder in VS Code terminal.

### Task 1
```bash
g++ CGPA_Calculator.cpp -o CGPA_Calculator
.\CGPA_Calculator
```

### Task 2
```bash
g++ Login_Registration.cpp -o Login_Registration
.\Login_Registration
```

### Task 4
```bash
g++ Banking_System.cpp -o Banking_System
.\Banking_System
```

## Important Notes

- All programs are written using C++98-compatible syntax.
- Run each program from its own project folder.
- Do not manually delete the generated text files if you want to keep saved records.
- In the Banking System, enter customer names as one word or use underscores instead of spaces.
