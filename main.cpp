#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Transaction Class
class Transaction {
public:
    string type;
    double amount;
    string details;

    Transaction(string t, double a, string d) {
        type = t;
        amount = a;
        details = d;
    }

    void display() {
        cout << type << " | Amount: Rs." << amount
             << " | " << details << endl;
    }
};

// Account Class
class Account {
public:
    int accountNumber;
    double balance;
    vector<Transaction> history;

    Account(int acc, double bal) {
        accountNumber = acc;
        balance = bal;
    }

    void deposit(double amount) {
        if(amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        balance += amount;
        history.push_back(Transaction("Deposit", amount, "Money added"));
        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if(amount <= 0 || amount > balance) {
            cout << "Invalid amount or insufficient balance!\n";
            return;
        }

        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount, "Money withdrawn"));
        cout << "Withdrawal successful!\n";
    }

    void transfer(Account &receiver, double amount) {
        if(amount <= 0 || amount > balance) {
            cout << "Invalid amount or insufficient balance!\n";
            return;
        }

        balance -= amount;
        receiver.balance += amount;

        history.push_back(Transaction("Transfer", amount, "Money sent"));
        receiver.history.push_back(Transaction("Received", amount, "Money received"));

        cout << "Transfer successful!\n";
    }

    void showBalance() {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Available Balance: Rs." << balance << endl;
    }

    void showHistory() {
        cout << "\nTransaction History:\n";

        if(history.empty()) {
            cout << "No transactions found.\n";
            return;
        }

        int start = (history.size() > 5) ? history.size() - 5 : 0;

        for(int i = start; i < history.size(); i++) {
            history[i].display();
        }
    }
};

// Customer Class
class Customer {
public:
    int customerId;
    string name;
    string phone;
    vector<Account> accounts;

    Customer(int id, string n, string p) {
        customerId = id;
        name = n;
        phone = p;
    }

    void createAccount(int acc, double initialBalance) {
        if(initialBalance < 0) {
            cout << "Invalid initial balance!\n";
            return;
        }

        accounts.push_back(Account(acc, initialBalance));
        cout << "Account created successfully!\n";
    }

    void showCustomer() {
        cout << "\nCustomer ID: " << customerId;
        cout << "\nName: " << name;
        cout << "\nPhone: " << phone << endl;
    }
};

// Main Function
int main() {
    Customer c1(101, "Aanya", "9876543210");

    int choice, acc, receiverAcc;
    double amount;

    c1.createAccount(1001, 5000);
    c1.createAccount(1002, 3000);

    do {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Customer Information\n";
        cout << "2. Create Account\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Money\n";
        cout << "6. Check Account Balance\n";
        cout << "7. View Recent Transactions\n";
        cout << "8. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            c1.showCustomer();
            break;

        case 2:
            cout << "Enter account number: ";
            cin >> acc;
            cout << "Enter initial balance: ";
            cin >> amount;
            c1.createAccount(acc, amount);
            break;

        case 3:
            cout << "Enter account number: ";
            cin >> acc;
            cout << "Enter amount: ";
            cin >> amount;

            for(auto &a : c1.accounts) {
                if(a.accountNumber == acc) {
                    a.deposit(amount);
                    break;
                }
            }
            break;

        case 4:
            cout << "Enter account number: ";
            cin >> acc;
            cout << "Enter amount: ";
            cin >> amount;

            for(auto &a : c1.accounts) {
                if(a.accountNumber == acc) {
                    a.withdraw(amount);
                    break;
                }
            }
            break;

        case 5:
            cout << "Enter sender account: ";
            cin >> acc;
            cout << "Enter receiver account: ";
            cin >> receiverAcc;
            cout << "Enter amount: ";
            cin >> amount;

            {
                Account *sender = nullptr;
                Account *receiver = nullptr;

                for(auto &a : c1.accounts) {
                    if(a.accountNumber == acc)
                        sender = &a;

                    if(a.accountNumber == receiverAcc)
                        receiver = &a;
                }

                if(sender && receiver && sender != receiver)
                    sender->transfer(*receiver, amount);
                else
                    cout << "Invalid account details!\n";
            }
            break;

        case 6:
            cout << "Enter account number: ";
            cin >> acc;

            for(auto &a : c1.accounts) {
                if(a.accountNumber == acc) {
                    a.showBalance();
                    break;
                }
            }
            break;

        case 7:
            cout << "Enter account number: ";
            cin >> acc;

            for(auto &a : c1.accounts) {
                if(a.accountNumber == acc) {
                    a.showHistory();
                    break;
                }
            }
            break;

        case 8:
            cout << "Thank you for using Banking System!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while(choice != 8);

    return 0;
}
