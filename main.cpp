#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

class Account {
public:
    int accNo;
    string name;
    float balance;
};

vector<Account> accounts;

void loadAccounts() {
    accounts.clear();

    ifstream file("accounts.txt");
    string line;

    while(getline(file, line)) {
        stringstream ss(line);

        Account a;

        ss >> a.accNo;
        ss.ignore();

        getline(ss, a.name, ',');

        ss >> a.balance;

        accounts.push_back(a);
    }

    file.close();
}

void saveAccounts() {
    ofstream file("accounts.txt");

    for(auto a : accounts) {
        file << a.accNo << " "
             << a.name << ","
             << a.balance << endl;
    }

    file.close();
}

void createAccount() {
    Account a;

    cout << "\nEnter Account Number: ";
    cin >> a.accNo;
    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, a.name);

    cout << "Enter Initial Balance: ";
    cin >> a.balance;

    accounts.push_back(a);

    saveAccounts();

    cout << "\nAccount Created Successfully!\n";
}

void depositMoney() {
    int accNo;
    float amount;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(auto &a : accounts) {
        if(a.accNo == accNo) {

            cout << "Enter Deposit Amount: ";
            cin >> amount;

            a.balance += amount;

            saveAccounts();

            cout << "\nAmount Deposited Successfully!\n";
            return;
        }
    }

    cout << "\nAccount Not Found!\n";
}

void withdrawMoney() {
    int accNo;
    float amount;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(auto &a : accounts) {
        if(a.accNo == accNo) {

            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if(amount > a.balance) {
                cout << "\nInsufficient Balance!\n";
                return;
            }

            a.balance -= amount;

            saveAccounts();

            cout << "\nWithdrawal Successful!\n";
            return;
        }
    }

    cout << "\nAccount Not Found!\n";
}

void checkBalance() {
    int accNo;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(auto a : accounts) {
        if(a.accNo == accNo) {

            cout << "\nCustomer Name: " << a.name;
            cout << "\nCurrent Balance: " << a.balance << endl;

            return;
        }
    }

    cout << "\nAccount Not Found!\n";
}

void displayAccounts() {

    if(accounts.empty()) {
        cout << "\nNo Accounts Found!\n";
        return;
    }

    cout << "\n===== ACCOUNT DETAILS =====\n";

    for(auto a : accounts) {

        cout << "\nAccount Number: " << a.accNo;
        cout << "\nCustomer Name: " << a.name;
        cout << "\nBalance: " << a.balance << endl;
    }
}

int main() {

    loadAccounts();

    int choice;

    do {

        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}
