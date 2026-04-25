 #include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <algorithm>
#include <windows.h>
#include <ctime>
#include <cmath>

using namespace std;

// Function to set text color
void SetColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// Function to position cursor
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Function to display animated text
void animateText(string text, int x, int y, int delay = 50, bool randomColor = true) {
    int colors[] = {9, 10, 11, 12, 13, 14};
    gotoxy(x, y);
    
    for (int i = 0; i < text.length(); i++) {
        if (randomColor) {
            SetColor(colors[rand() % 6]);
        } else {
            SetColor(14); // Yellow if not random
        }
        cout << text[i];
        Sleep(delay);
    }
    SetColor(15); // Reset to white
}

// Function to draw a horizontal line
void drawLine(int x, int y, int length, int color, char pattern = '-') {
    gotoxy(x, y);
    SetColor(color);
    for (int i = 0; i < length; i++) {
        cout << pattern;
    }
    SetColor(15); // Reset to white
}

// Function for loading animation
void loadingAnimation() {
    system("cls");
    gotoxy(35, 10);
    cout << "System Initializing";
    gotoxy(30, 12);
    
    for (int i = 0; i < 20; i++) {
        SetColor(10 + (i % 6));
        cout << char(219); // Block character
        Sleep(100);
    }
    SetColor(15);
}

// Function to draw a circle (approximation)
void drawCircle(int x, int y, int radius, int color) {
    SetColor(color);
    for (double angle = 0; angle < 360; angle += 10) {
        int px = x + radius * cos(angle * 3.14159 / 180);
        int py = y + radius * sin(angle * 3.14159 / 180);
        gotoxy(px, py);
        cout << "*";
    }
    SetColor(15);
}

// Function to display bank logo
void displayLogo() {
    // Bank building
    SetColor(11);
    gotoxy(50, 8);
    cout << "    /\\";
    gotoxy(50, 9);
    cout << "   /  \\";
    gotoxy(50, 10);
    cout << "  /    \\";
    gotoxy(50, 11);
    cout << " /\\";
    gotoxy(50, 12);
    cout << "|  BANK  |";
    gotoxy(50, 13);
    cout << "||";
    
    // Dollar sign inside
    SetColor(10);
    gotoxy(54, 11);
    cout << "$";
    
    // Animated rays around the logo
    for (int i = 0; i < 8; i++) {
        SetColor(14);
        int x = 54 + 5 * cos(i * 45 * 3.14159 / 180);
        int y = 10 + 3 * sin(i * 45 * 3.14159 / 180);
        gotoxy(x, y);
        cout << "*";
        Sleep(100);
    }
}

// Function to display decorative elements
void displayDecorations() {
    // Floating dollar signs
    SetColor(10);
    for (int i = 0; i < 5; i++) {
        int x = 20 + rand() % 60;
        int y = 5 + rand() % 10;
        gotoxy(x, y);
        cout << "$";
    }
    
    // Binary code rain effect
    SetColor(8); // Gray color
    for (int i = 0; i < 10; i++) {
        int x = 10 + rand() % 70;
        int y = 15 + rand() % 10;
        gotoxy(x, y);
        cout << (rand() % 2);
        Sleep(50);
    }
    SetColor(15);
}

// Function to display date and time
void displayDateTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    
    gotoxy(60, 3);
    SetColor(13);
    cout << "Date: " << 1900 + ltm->tm_year << "-" 
         << 1 + ltm->tm_mon << "-" << ltm->tm_mday;
    
    gotoxy(60, 4);
    cout << "Time: " << ltm->tm_hour << ":" 
         << ltm->tm_min << ":" << ltm->tm_sec;
    SetColor(15);
}

// Function to display welcome message
void displayWelcomeMessage() {
    // Top border
    drawLine(10, 5, 60, 11, '=');
    
    // Main title
    animateText("WELCOME TO BANK MANAGEMENT SYSTEM", 15, 7);
    
    // Bottom border
    drawLine(10, 9, 60, 11, '=');
    
    // Subtitle with different animation
    animateText("| Secure | Reliable | ", 25, 11, 70, false);
    
    // Additional decorative text
    SetColor(9);
    gotoxy(20, 15);
    cout << "Your Trusted Financial Partner Since 1985";
    
    // Animated features list
    string features[] = {
        "24/7 Online Banking",
        "Advanced Security",
        "Instant Transactions",
        "Personalized Services",
        "Worldwide Support"
    };
    
    for (int i = 0; i < 5; i++) {
        SetColor(11 + i);
        gotoxy(20, 17 + i);
        cout << char(16) << " " << features[i];
        Sleep(200);
    }
}

// Function to display contact information
void displayContactInfo() {
    SetColor(12);
    gotoxy(20, 24);
    cout << "Contact Us:";
    SetColor(15);
    gotoxy(20, 25);
    cout << "Phone: +1 (800) 123-4567";
    gotoxy(20, 26);
    cout << "Email: info@prestigebank.com";
    gotoxy(20, 27);
    cout << "Address: 123 Financial District, New York";
}

// Function for entry animation
void entryAnimation() {
    system("cls");
    for (int i = 0; i < 5; i++) {
        gotoxy(35, 15);
        SetColor(12 + i);
        cout << "STARTING SYSTEM" << string(i + 1, '.');
        Sleep(300);
    }
    system("cls");
}

// Abstract base class
class Account {
public:
    virtual void showDetails() = 0;
    virtual void modifyDetails() = 0;
};

// Person class
class Person {
protected:
    string name, email;
};

// BankEntity (base for User and Admin)
class BankEntity : public Account, public Person {
protected:
    string accNumber, address, accType, password;
    double balance;
public:
    BankEntity() : balance(0.0) {}
};

// File operations
class FileManager {
public:
    static void writeToFile(const string& filename, const string& data) {
        ofstream file(filename.c_str(), ios::app);
        file << data << "\n";
        file.close();
    }

    static vector<string> readAllLines(const string& filename) {
        ifstream file(filename.c_str());
        string line;
        vector<string> lines;
        while (getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
        return lines;
    }

    static void overwriteFile(const string& filename, const vector<string>& lines) {
        ofstream file(filename.c_str());
        for (const string& line : lines) {
            file << line << "\n";
        }
        file.close();
    }
};

// Transaction operations
class TransactionManager {
public:
    static void recordTransaction(const string& accNum, const string& type, double amount) {
        FileManager::writeToFile("txn_" + accNum + ".txt", type + ": " + to_string(amount));
    }

    static void showTransactionHistory(const string& accNum) {
        vector<string> history = FileManager::readAllLines("txn_" + accNum + ".txt");
        if (history.empty()) {
            cout << "No transaction history found.\n";
            return;
        }
        cout << "Transaction History:\n";
        for (const string& line : history)
            cout << line << endl;
    }
};

// Additional user-related class
class Security {
protected:
    bool validatePassword(const string& pass) {
        return pass.length() >= 6;
    }
};

// Additional user feature
class Notification {
public:
    static void showNotification(const string& msg) {
        cout << "[Notification] " << msg << endl;
    }
};

// User class
class User : public BankEntity, public Security {
public:
    void signUp() {
        cin.ignore();
        cout << "Enter Name: "; getline(cin, name);
        cout << "Enter Account Number: "; getline(cin, accNumber);
        cout << "Enter Address: "; getline(cin, address);
        cout << "Enter Account Type (Saving/Current): "; getline(cin, accType);
        cout << "Enter Email: "; getline(cin, email);
        do {
            cout << "Set Password: "; getline(cin, password);
            if (!validatePassword(password))
                cout << "Password too short. Try again.\n";
        } while (!validatePassword(password));

        cout << "Enter Initial Amount: "; cin >> balance;

        string data = accNumber + "|" + name + "|" + address + "|" + accType + "|" + email + "|" + password + "|" + to_string(balance);
        FileManager::writeToFile("users.txt", data);

        Notification::showNotification("Account created successfully.");
    }

    bool login(const string& accNum, const string& pass) {
        vector<string> lines = FileManager::readAllLines("users.txt");
        for (const string& line : lines) {
            istringstream ss(line);
            string aNum, aName, aAddress, aType, aEmail, aPass;
            double aBalance;
            getline(ss, aNum, '|'); getline(ss, aName, '|'); getline(ss, aAddress, '|');
            getline(ss, aType, '|'); getline(ss, aEmail, '|'); getline(ss, aPass, '|'); ss >> aBalance;

            if (aNum == accNum && aPass == pass) {
                accNumber = aNum; name = aName; address = aAddress;
                accType = aType; email = aEmail; password = aPass; balance = aBalance;
                return true;
            }
        }
        return false;
    }

    void showDetails() override {
        cout << "\n--- Account Details ---\n";
        cout << "Name: " << name << "\nAccount Number: " << accNumber << "\nAddress: " << address
             << "\nAccount Type: " << accType << "\nEmail: " << email << "\nBalance: Rs." << balance << "\n";
        TransactionManager::showTransactionHistory(accNumber);
    }

    void modifyDetails() override {
        cin.ignore();
        string newAddress, newEmail;
        cout << "Enter new address: "; getline(cin, newAddress);
        cout << "Enter new email: "; getline(cin, newEmail);

        vector<string> lines = FileManager::readAllLines("users.txt");
        for (string& line : lines) {
            istringstream ss(line);
            string acc, n, addr, type, mail, pass;
            double bal;
            getline(ss, acc, '|'); getline(ss, n, '|'); getline(ss, addr, '|');
            getline(ss, type, '|'); getline(ss, mail, '|'); getline(ss, pass, '|'); ss >> bal;

            if (acc == accNumber) {
                line = acc + "|" + n + "|" + newAddress + "|" + type + "|" + newEmail + "|" + pass + "|" + to_string(bal);
            }
        }
        FileManager::overwriteFile("users.txt", lines);
        address = newAddress;
        email = newEmail;
        Notification::showNotification("Details updated.");
    }

    void deposit() {
        double amt;
        cout << "Enter amount to deposit: "; cin >> amt;
        balance += amt;
        updateBalance();
        TransactionManager::recordTransaction(accNumber, "Deposit", amt);
        cout << "Deposit successful. New balance: Rs." << balance << "\n";
    }

    void withdraw() {
        double amt;
        cout << "Enter amount to withdraw: "; cin >> amt;
        if (balance - amt < 500) {
            cout << "Insufficient funds. Minimum balance of Rs.500 required.\n";
        } else {
            balance -= amt;
            updateBalance();
            TransactionManager::recordTransaction(accNumber, "Withdraw", amt);
            cout << "Withdrawal successful. New balance: Rs." << balance << "\n";
        }
    }

    void updateBalance() {
        vector<string> lines = FileManager::readAllLines("users.txt");
        for (string& line : lines) {
            istringstream ss(line);
            string acc, n, addr, type, mail, pass;
            double bal;
            getline(ss, acc, '|'); getline(ss, n, '|'); getline(ss, addr, '|');
            getline(ss, type, '|'); getline(ss, mail, '|'); getline(ss, pass, '|'); ss >> bal;

            if (acc == accNumber) {
                line = acc + "|" + n + "|" + addr + "|" + type + "|" + mail + "|" + pass + "|" + to_string(balance);
            }
        }
        FileManager::overwriteFile("users.txt", lines);
    }
};

// Admin helper class
class Logger {
public:
    static void log(const string& msg) {
        FileManager::writeToFile("admin_log.txt", msg);
    }
};

// Admin operations
class Admin : public Logger {
public:
    bool login(const string& user, const string& pass) {
        return (user == "admin" && pass == "786786");
    }

    void deleteUser() {
        string accNum;
        cout << "Enter account number to delete: "; cin >> accNum;

        vector<string> lines = FileManager::readAllLines("users.txt");
        auto it = remove_if(lines.begin(), lines.end(), [&](string& line) {
            return line.substr(0, accNum.size()) == accNum;
        });

        if (it != lines.end()) {
            lines.erase(it, lines.end());
            FileManager::overwriteFile("users.txt", lines);
            log("Deleted user with account: " + accNum);
            cout << "Account deleted successfully.\n";
        } else {
            cout << "Account not found.\n";
        }
    }

    void viewAllUsers() {
        vector<string> lines = FileManager::readAllLines("users.txt");
        cout << "\n--- All User Accounts ---\n";
        for (string& line : lines) {
            replace(line.begin(), line.end(), '|', ' ');
            cout << line << endl;
        }
    }

    void exportToCSV() {
        vector<string> lines = FileManager::readAllLines("users.txt");
        ofstream csv("users_export.csv");
        csv << "AccountNumber,Name,Address,AccountType,Email,Password,Balance\n";
        for (string& line : lines) {
            replace(line.begin(), line.end(), '|', ',');
            csv << line << "\n";
        }
        csv.close();
        cout << "Exported to users_export.csv\n";
    }
};

void clearScreen() {
    system("cls");
}

void showWelcomeScreen() {
    // Seed random number generator
    srand(time(0));
    
    // Entry animation
    entryAnimation();
    
    // Loading animation
    loadingAnimation();
    
    // Clear screen for main display
    system("cls");
    
    // Display all components
    displayDateTime();
    displayLogo();
    displayDecorations();
    displayWelcomeMessage();
    displayContactInfo();
    
    // Draw a circle for visual effect
    drawCircle(15, 20, 5, 13);
    
    // Final prompt
    SetColor(14);
    gotoxy(25, 30);
    cout << "Press any key to continue to login...";
    cin.get(); // Wait for user input
    
    // Exit animation
    system("cls");
    gotoxy(35, 15);
    animateText("Redirecting to Secure Login", 25, 15);
    Sleep(1000);
    system("cls");
}

void mainMenu() {
    int choice;
    while (true) {
        SetColor(11);
        cout << "\n----- Welcome to Bank Management System -----\n";
        SetColor(15);
        cout << "1. Login\n2. Sign Up\n3. Exit\nEnter your choice: ";
        cin >> choice;
        clearScreen();

        if (choice == 1) {
            int role;
            cout << "1. Login as Admin\n2. Login as User\nEnter choice: ";
            cin >> role;
            clearScreen();

            if (role == 1) {
                string user, pass;
                cout << "Enter Admin Username: "; cin >> user;
                cout << "Enter Password: "; cin >> pass;

                Admin admin;
                if (admin.login(user, pass)) {
                    clearScreen();
                    int adminChoice;
                    do {
                        SetColor(12);
                        cout << "\n--- Admin Panel ---\n";
                        SetColor(15);
                        cout << "1. Delete User Account\n2. View All Users\n3. Export Users to CSV\n4. Logout\nEnter choice: ";
                        cin >> adminChoice;
                        switch (adminChoice) {
                            case 1: admin.deleteUser(); break;
                            case 2: admin.viewAllUsers(); break;
                            case 3: admin.exportToCSV(); break;
                        }
                    } while (adminChoice != 4);
                } else {
                    cout << "Invalid Admin Credentials.\n";
                }

            } else if (role == 2) {
                string accNum, pass;
                cout << "Enter Account Number: ";
                cin >> accNum;
                cout << "Enter Password: ";
                cin >> pass;

                User user;
                if (user.login(accNum, pass)) {
                    clearScreen();
                    int userChoice;
                    do {
                        SetColor(10);
                        cout << "\n--- User Menu ---\n";
                        SetColor(15);
                        cout << "1. Show Details\n2. Modify Details\n3. Deposit\n4. Withdraw\n5. Transaction History\n6. Logout\nEnter choice: ";
                        cin >> userChoice;
                        switch (userChoice) {
                            case 1: user.showDetails(); break;
                            case 2: user.modifyDetails(); break;
                            case 3: user.deposit(); break;
                            case 4: user.withdraw(); break;
                            case 5: TransactionManager::showTransactionHistory(accNum); break;
                        }
                    } while (userChoice != 6);
                } else {
                    cout << "Invalid credentials.\n";
                }
            }

        } else if (choice == 2) {
            User newUser;
            newUser.signUp();
            clearScreen();
        } else {
            cout << "Thank you for using Bank Management System.\n";
            break;
        }
    }
}

int main() {
    showWelcomeScreen();
    mainMenu();
}
