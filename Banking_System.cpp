#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Customer {
public:
    int customerId;
    string name;
    string phone;

    Customer(int id, string n, string p) {
        customerId = id;
        name = n;
        phone = p;
    }
};

class Account {
public:
    int accountNumber;
    int customerId;
    double balance;

    Account(int a, int c, double b) {
        accountNumber = a;
        customerId = c;
        balance = b;
    }
};

class Transaction {
public:
    int accountNumber;
    string type;
    double amount;

    Transaction(int a, string t, double amt) {
        accountNumber = a;
        type = t;
        amount = amt;
    }
};

vector<Customer> customers;
vector<Account> accounts;
vector<Transaction> transactions;

int nextCustomerId = 1;
int nextAccountNumber = 1001;

Account* findAccount(int number) {
    for (auto &a : accounts) {
        if (a.accountNumber == number)
            return &a;
    }
    return nullptr;
}

void createCustomer() {
    string name, phone;

    cout << "\nEnter customer name: ";
    getline(cin >> ws, name);

    cout << "Enter phone number: ";
    getline(cin, phone);

    customers.emplace_back(nextCustomerId, name, phone);

    cout << "\nCustomer created successfully!";
    cout << "\nCustomer ID: " << nextCustomerId;

    nextCustomerId++;
}

void createAccount() {
    int id;
    double initialBalance;

    cout << "\nEnter customer ID: ";
    cin >> id;

    bool found = false;

    for (auto &c : customers) {
        if (c.customerId == id)
            found = true;
    }

    if (!found) {
        cout << "Customer not found!";
        return;
    }

    cout << "Enter initial deposit: ";
    cin >> initialBalance;

    if (cin.fail() || initialBalance < 0) {
        cout << "Invalid amount!";
        return;
    }

    accounts.emplace_back(
        nextAccountNumber, id, initialBalance
    );

    cout << "\nAccount created successfully!";
    cout << "\nAccount Number: " << nextAccountNumber;

    if (initialBalance > 0) {
        transactions.emplace_back(
            nextAccountNumber, "Initial Deposit",
            initialBalance
        );
    }

    nextAccountNumber++;
}

void depositMoney() {
    int number;
    double amount;

    cout << "\nEnter account number: ";
    cin >> number;

    Account* a = findAccount(number);

    if (a == nullptr) {
        cout << "Account not found!";
        return;
    }

    cout << "Enter deposit amount: ";
    cin >> amount;

    if (cin.fail() || amount <= 0) {
        cout << "Invalid amount!";
        return;
    }

    a->balance += amount;

    transactions.emplace_back(
        number, "Deposit", amount
    );

    cout << "Deposit successful!";
    cout << "\nNew Balance: " << a->balance;
}

void withdrawMoney() {
    int number;
    double amount;

    cout << "\nEnter account number: ";
    cin >> number;

    Account* a = findAccount(number);

    if (a == nullptr) {
        cout << "Account not found!";
        return;
    }

    cout << "Enter withdrawal amount: ";
    cin >> amount;

    if (cin.fail() || amount <= 0) {
        cout << "Invalid amount!";
        return;
    }

    if (amount > a->balance) {
        cout << "Insufficient balance!";
        return;
    }

    a->balance -= amount;

    transactions.emplace_back(
        number, "Withdrawal", amount
    );

    cout << "Withdrawal successful!";
    cout << "\nRemaining Balance: " << a->balance;
}

void transferMoney() {
    int from, to;
    double amount;

    cout << "\nEnter sender account number: ";
    cin >> from;

    cout << "Enter receiver account number: ";
    cin >> to;

    Account* sender = findAccount(from);
    Account* receiver = findAccount(to);

    if (sender == nullptr || receiver == nullptr) {
        cout << "Invalid account number!";
        return;
    }

    if (from == to) {
        cout << "Cannot transfer to same account!";
        return;
    }

    cout << "Enter transfer amount: ";
    cin >> amount;

    if (cin.fail() || amount <= 0) {
        cout << "Invalid amount!";
        return;
    }

    if (amount > sender->balance) {
        cout << "Insufficient balance!";
        return;
    }

    sender->balance -= amount;
    receiver->balance += amount;

    transactions.emplace_back(
        from, "Transfer Sent", amount
    );

    transactions.emplace_back(
        to, "Transfer Received", amount
    );

    cout << "Transfer successful!";
}

void showAccount() {
    int number;

    cout << "\nEnter account number: ";
    cin >> number;

    Account* a = findAccount(number);

    if (a == nullptr) {
        cout << "Account not found!";
        return;
    }

    cout << "\n===== ACCOUNT DETAILS =====\n";

    cout << "Account Number: " << a->accountNumber;
    cout << "\nCustomer ID: " << a->customerId;

    for (auto &c : customers) {
        if (c.customerId == a->customerId) {
            cout << "\nCustomer Name: " << c.name;
            cout << "\nPhone: " << c.phone;
        }
    }

    cout << fixed << setprecision(2);
    cout << "\nBalance: " << a->balance;
}

void showHistory() {
    int number;

    cout << "\nEnter account number: ";
    cin >> number;

    if (findAccount(number) == nullptr) {
        cout << "Account not found!";
        return;
    }

    cout << "\n===== TRANSACTION HISTORY =====\n";

    bool found = false;

    for (auto &t : transactions) {
        if (t.accountNumber == number) {
            cout << t.type
                 << " : " << fixed << setprecision(2)
                 << t.amount << endl;
            found = true;
        }
    }

    if (!found)
        cout << "No transactions found.";
}

int main() {
    int choice;

    do {
        cout << "\n\n================================";
        cout << "\n       BANKING SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Customer";
        cout << "\n2. Create Account";
        cout << "\n3. Deposit Money";
        cout << "\n4. Withdraw Money";
        cout << "\n5. Transfer Money";
        cout << "\n6. Account Details";
        cout << "\n7. Transaction History";
        cout << "\n8. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice!";
            continue;
        }

        switch (choice) {
            case 1: createCustomer(); break;
            case 2: createAccount(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: transferMoney(); break;
            case 6: showAccount(); break;
            case 7: showHistory(); break;
            case 8:
                cout << "Thank you for using Banking System!";
                break;
            default:
                cout << "Invalid choice!";
        }

    } while (choice != 8);

    return 0;
}