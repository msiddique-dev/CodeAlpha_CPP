#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <algorithm>
using namespace std;

// Get current timestamp
string getTime() {
    time_t now = time(0);
    string dt = ctime(&now);
    dt.pop_back(); // remove newline
    return dt;
}

// ─── Transaction ────────────────────────────────────
struct Transaction {
    string type;
    double amount;
    string timestamp;
    double balanceAfter;
};

// ─── Account ────────────────────────────────────────
class Account {
public:
    string accountNumber;
    string type; // Savings / Current
    double balance;
    vector<Transaction> history;

    Account(string accNum, string accType, double initialDeposit) {
        accountNumber = accNum;
        type = accType;
        balance = initialDeposit;
        history.push_back({"Account Opened", initialDeposit, getTime(), initialDeposit});
    }

    void deposit(double amount) {
        balance += amount;
        history.push_back({"Deposit", amount, getTime(), balance});
        cout << "Deposited $" << fixed << setprecision(2) << amount
             << " | New Balance: $" << balance << endl;
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance! Available: $" << fixed << setprecision(2) << balance << endl;
            return false;
        }
        balance -= amount;
        history.push_back({"Withdrawal", amount, getTime(), balance});
        cout << "Withdrawn $" << fixed << setprecision(2) << amount
             << " | New Balance: $" << balance << endl;
        return true;
    }

    void showHistory() {
        cout << "\n--- Transaction History [" << accountNumber << "] ---" << endl;
        cout << left << setw(22) << "Time"
             << setw(15) << "Type"
             << setw(12) << "Amount"
             << setw(12) << "Balance" << endl;
        cout << string(61, '-') << endl;
        // Show last 10
        int start = max(0, (int)history.size() - 10);
        for (int i = start; i < (int)history.size(); i++) {
            auto& t = history[i];
            cout << left << setw(22) << t.timestamp.substr(4, 16)
                 << setw(15) << t.type
                 << "$" << setw(11) << fixed << setprecision(2) << t.amount
                 << "$" << setw(11) << t.balanceAfter << endl;
        }
    }

    void showInfo() {
        cout << "  Account No : " << accountNumber << endl;
        cout << "  Type       : " << type << endl;
        cout << "  Balance    : $" << fixed << setprecision(2) << balance << endl;
    }
};

// ─── Customer ───────────────────────────────────────
class Customer {
public:
    string customerId;
    string name;
    string phone;
    string pin;
    vector<Account> accounts;

    Customer(string id, string n, string ph, string p) {
        customerId = id;
        name = n;
        phone = ph;
        pin = p;
    }

    bool verifyPin(string p) { return pin == p; }

    Account* getAccount(string accNum) {
        for (auto& a : accounts)
            if (a.accountNumber == accNum) return &a;
        return nullptr;
    }

    void showAccounts() {
        cout << "\nAccounts for " << name << ":" << endl;
        for (auto& a : accounts) {
            cout << "  -----------------------" << endl;
            a.showInfo();
        }
    }
};

// ─── Bank ────────────────────────────────────────────
class Bank {
    vector<Customer> customers;
    int nextAccNum = 1001;
    int nextCustId = 1;

    Customer* findCustomer(string id) {
        for (auto& c : customers)
            if (c.customerId == id) return &c;
        return nullptr;
    }

public:
    void createCustomer() {
        cout << "\n--- New Customer Registration ---" << endl;
        string name, phone, pin, confirm;

        cin.ignore();
        cout << "Full Name    : "; getline(cin, name);
        cout << "Phone        : "; getline(cin, phone);

        cout << "Set PIN (4 digits): "; cin >> pin;
        while (pin.length() != 4 || !all_of(pin.begin(), pin.end(), ::isdigit)) {
            cout << "Invalid! Enter 4-digit PIN: ";
            cin >> pin;
        }
        cout << "Confirm PIN  : "; cin >> confirm;
        while (confirm != pin) {
            cout << "PIN mismatch! Confirm PIN: ";
            cin >> confirm;
        }

        string accType;
        cout << "Account Type (1=Savings / 2=Current): ";
        int choice; cin >> choice;
        accType = (choice == 2) ? "Current" : "Savings";

        double deposit;
        cout << "Initial Deposit ($): "; cin >> deposit;
        while (deposit < 0) {
            cout << "Invalid amount! Enter deposit: ";
            cin >> deposit;
        }

        string custId = "CUST" + to_string(nextCustId++);
        string accNum = "ACC" + to_string(nextAccNum++);

        Customer newCust(custId, name, phone, pin);
        newCust.accounts.push_back(Account(accNum, accType, deposit));
        customers.push_back(newCust);

        cout << "\n========================================" << endl;
        cout << "  Account Created Successfully!" << endl;
        cout << "  Customer ID : " << custId << endl;
        cout << "  Account No  : " << accNum << endl;
        cout << "  Keep your Customer ID safe!" << endl;
        cout << "========================================" << endl;
    }

    void login() {
        cout << "\n--- Customer Login ---" << endl;
        string custId, pin;
        cout << "Customer ID : "; cin >> custId;
        cout << "PIN         : "; cin >> pin;

        Customer* c = findCustomer(custId);
        if (!c || !c->verifyPin(pin)) {
            cout << "Invalid Customer ID or PIN!" << endl;
            return;
        }

        cout << "\nWelcome, " << c->name << "!" << endl;
        customerMenu(c);
    }

    void customerMenu(Customer* c) {
        int choice;
        do {
            cout << "\n======= Account Menu =======" << endl;
            cout << "1. View Accounts" << endl;
            cout << "2. Deposit" << endl;
            cout << "3. Withdraw" << endl;
            cout << "4. Transfer" << endl;
            cout << "5. Transaction History" << endl;
            cout << "6. Open New Account" << endl;
            cout << "0. Logout" << endl;
            cout << "Choice: "; cin >> choice;

            if (choice == 1) {
                c->showAccounts();

            } else if (choice == 2) {
                c->showAccounts();
                string accNum;
                cout << "Account No: "; cin >> accNum;
                Account* acc = c->getAccount(accNum);
                if (!acc) { cout << "Account not found!"; continue; }
                double amt;
                cout << "Amount: $"; cin >> amt;
                if (amt <= 0) { cout << "Invalid amount!"; continue; }
                acc->deposit(amt);

            } else if (choice == 3) {
                c->showAccounts();
                string accNum;
                cout << "Account No: "; cin >> accNum;
                Account* acc = c->getAccount(accNum);
                if (!acc) { cout << "Account not found!"; continue; }
                double amt;
                cout << "Amount: $"; cin >> amt;
                if (amt <= 0) { cout << "Invalid amount!"; continue; }
                acc->withdraw(amt);

            } else if (choice == 4) {
                c->showAccounts();
                string fromAcc, toAccNum;
                cout << "From Account No: "; cin >> fromAcc;
                Account* from = c->getAccount(fromAcc);
                if (!from) { cout << "Account not found!"; continue; }

                cout << "To Account No (any): "; cin >> toAccNum;
                double amt;
                cout << "Amount: $"; cin >> amt;
                if (amt <= 0) { cout << "Invalid amount!"; continue; }

                // Find target account across all customers
                Account* to = nullptr;
                for (auto& cust : customers) {
                    to = cust.getAccount(toAccNum);
                    if (to) break;
                }
                if (!to) { cout << "Target account not found!"; continue; }
                if (from->accountNumber == to->accountNumber) {
                    cout << "Cannot transfer to same account!"; continue;
                }
                if (from->withdraw(amt)) {
                    to->deposit(amt);
                    cout << "Transfer successful!" << endl;
                }

            } else if (choice == 5) {
                c->showAccounts();
                string accNum;
                cout << "Account No: "; cin >> accNum;
                Account* acc = c->getAccount(accNum);
                if (!acc) { cout << "Account not found!"; continue; }
                acc->showHistory();

            } else if (choice == 6) {
                string accType;
                cout << "Account Type (1=Savings / 2=Current): ";
                int t; cin >> t;
                accType = (t == 2) ? "Current" : "Savings";
                double dep;
                cout << "Initial Deposit ($): "; cin >> dep;
                string accNum = "ACC" + to_string(nextAccNum++);
                c->accounts.push_back(Account(accNum, accType, dep));
                cout << "New Account Created: " << accNum << endl;
            }

        } while (choice != 0);
        cout << "Logged out. Goodbye, " << c->name << "!" << endl;
    }

    void run() {
        int choice;
        do {
            cout << "\n=============================" << endl;
            cout << "   CodeAlpha Banking System  " << endl;
            cout << "=============================" << endl;
            cout << "1. New Customer" << endl;
            cout << "2. Login" << endl;
            cout << "0. Exit" << endl;
            cout << "Choice: "; cin >> choice;

            if (choice == 1) createCustomer();
            else if (choice == 2) login();

        } while (choice != 0);
        cout << "Thank you for using CodeAlpha Bank!" << endl;
    }
};

int main() {
    Bank bank;
    bank.run();
    return 0;
}
