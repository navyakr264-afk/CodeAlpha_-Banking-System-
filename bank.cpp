#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Transaction {
public:
    string type;       
    double amount;
    string details;    

    Transaction(string t, double a, string d = "")
        : type(t), amount(a), details(d) {}
};

class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNo, double initialBalance = 0.0)
        : accountNumber(accNo), balance(initialBalance) {}

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        balance += amount;
        history.emplace_back("Deposit", amount);
        cout << "Deposited " << amount << " successfully.\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Error: Insufficient balance.\n";
            return;
        }
        balance -= amount;
        history.emplace_back("Withdrawal", amount);
        cout << "Withdrew " << amount << " successfully.\n";
    }

    void transfer(Account &toAccount, double amount) {
        if (amount > balance) {
            cout << "Error: Insufficient balance for transfer.\n";
            return;
        }
        balance -= amount;
        toAccount.balance += amount;
        history.emplace_back("Transfer", amount, "to Account " + to_string(toAccount.getAccountNumber()));
        toAccount.history.emplace_back("Transfer", amount, "from Account " + to_string(accountNumber));
        cout << "Transferred " << amount << " to Account " << toAccount.getAccountNumber() << " successfully.\n";
    }

    void showTransactions() const {
        cout << "\nTransaction History for Account " << accountNumber << ":\n";
        for (const auto &t : history) {
            cout << setw(12) << t.type << " | Amount: " << t.amount;
            if (!t.details.empty()) cout << " | " << t.details;
            cout << endl;
        }
    }

    void showInfo() const {
        cout << "\nAccount Number: " << accountNumber
             << "\nBalance: " << balance << endl;
    }
};

class Customer {
private:
    string name;
    int customerID;
    vector<Account> accounts;

public:
    Customer(string n, int id) : name(n), customerID(id) {}

    void createAccount(int accNo, double initialBalance = 0.0) {
        accounts.emplace_back(accNo, initialBalance);
        cout << "Account " << accNo << " created successfully for " << name << ".\n";
    }

    Account* getAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNo) return &acc;
        }
        cout << "Error: Account not found.\n";
        return nullptr;
    }

    void showCustomerInfo() const {
        cout << "\nCustomer Name: " << name
             << "\nCustomer ID: " << customerID << endl;
        for (const auto &acc : accounts) {
            acc.showInfo();
        }
    }
};

int main() {
    Customer c1("Alice", 101);
    c1.createAccount(1001, 500.0);
    c1.createAccount(1002, 1000.0);

    Account* acc1 = c1.getAccount(1001);
    Account* acc2 = c1.getAccount(1002);

    if (acc1 && acc2) {
        acc1->deposit(200);
        acc1->withdraw(100);
        acc1->transfer(*acc2, 150);

        acc1->showInfo();
        acc2->showInfo();

        acc1->showTransactions();
        acc2->showTransactions();
    }

    c1.showCustomerInfo();

    return 0;
}