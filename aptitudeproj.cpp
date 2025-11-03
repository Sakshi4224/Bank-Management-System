#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

// Utility: Format money to 2 decimal places
string money(double x) {
    ostringstream oss;
    oss << fixed << setprecision(2) << x;
    return oss.str();
}

// 🏦 Account Class
class Account {
    string name;
    int accNo;
    double balance;
    vector<string> history;  // Stores transaction history

public:
    Account(const string &n, int no, double bal)
        : name(n), accNo(no), balance(bal) {
        history.push_back("Account created with balance ₹" + money(bal));
    }

    void deposit(double amt) {
        if (amt <= 0) {
            cout << "\n⚠️  Invalid deposit amount!\n";
            return;
        }
        balance += amt;
        history.push_back("Deposited ₹" + money(amt));
        cout << "\n✅ Deposit Successful!";
        cout << "\n💰 Current Balance: ₹" << money(balance) << endl;
    }

    void display() const {
        cout << "\n📄 Account Details\n";
        cout << "👤 Name: " << name << endl;
        cout << "🏦 Account Number: " << accNo << endl;
        cout << "💰 Balance: ₹" << money(balance) << endl;
    }

    void showHistory() const {
        cout << "\n📜 Transaction History\n";
        cout << "-------------------------------\n";
        for (const auto &entry : history)
            cout << "• " << entry << endl;
        cout << "-------------------------------\n";
    }
};

// 🧩 Main Program
int main() {
    Account *acc = nullptr;
    int choice;

    do {
        cout << "\n============================================";
        cout << "\n        🏦 BANK MANAGEMENT SYSTEM 🏦        ";
        cout << "\n============================================";
        cout << "\n1️⃣  Create New Account";
        cout << "\n2️⃣  Deposit Money";
        cout << "\n3️⃣  Show Account Details";
        cout << "\n4️⃣  View Transaction History";
        cout << "\n0️⃣  Exit";
        cout << "\n--------------------------------------------";
        cout << "\n👉 Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cin.ignore();
                string name;
                int accNo;
                double bal;
                cout << "\n👤 Enter Name: ";
                getline(cin, name);
                cout << "🏦 Enter Account Number: ";
                cin >> accNo;
                cout << "💰 Enter Initial Balance: ₹";
                cin >> bal;
                if (acc) delete acc;  // delete old account if exists
                acc = new Account(name, accNo, bal);
                cout << "\n🎉 Account Created Successfully!\n";
                break;
            }

            case 2: {
                if (!acc) {
                    cout << "\n⚠️  Please create an account first!\n";
                    break;
                }
                double amt;
                cout << "\nEnter Deposit Amount: ₹";
                cin >> amt;
                acc->deposit(amt);
                break;
            }

            case 3: {
                if (!acc) cout << "\n⚠️  No account found!\n";
                else acc->display();
                break;
            }

            case 4: {
                if (!acc) cout << "\n⚠️  No account found!\n";
                else acc->showHistory();
                break;
            }

            case 0:
                cout << "\n🙏 Thank you for using the system!\n";
                break;

            default:
                cout << "\n⚠️  Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    if (acc) delete acc;
    return 0;
}