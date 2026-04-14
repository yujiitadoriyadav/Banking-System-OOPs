#pragma once
#include <vector>
#include <fstream>
#include <memory>
#include "SavingsAccount.h"
#include "CurrentAccount.h"
using namespace std;

class Bank {
    vector<unique_ptr<Account>> accounts;   // smart pointers
    string bankName;

    // Find account by number — returns pointer or nullptr
    Account* findAccount(int accNo) {
        for (auto& acc : accounts)
            if (acc->getAccNo() == accNo)
                return acc.get();
        return nullptr;
    }

public:
    Bank(string name) : bankName(name) {
        cout << "Welcome to " << bankName << "!\n";
    }

    // Create savings account
    void createSavings(string name, int accNo, double balance) {
        if (findAccount(accNo))
            throw DuplicateAccountException(accNo);
        accounts.push_back(
            make_unique<SavingsAccount>(name, accNo, balance));
        cout << "Savings account created! Acc No: " << accNo << "\n";
    }

    // Create current account
    void createCurrent(string name, int accNo, double balance) {
        if (findAccount(accNo))
            throw DuplicateAccountException(accNo);
        accounts.push_back(
            make_unique<CurrentAccount>(name, accNo, balance));
        cout << "Current account created! Acc No: " << accNo << "\n";
    }

    // Deposit
    void deposit(int accNo, double amount) {
        Account* acc = findAccount(accNo);
        if (!acc) throw AccountNotFoundException(accNo);
        acc->deposit(amount);
    }

    // Withdraw
    void withdraw(int accNo, double amount) {
        Account* acc = findAccount(accNo);
        if (!acc) throw AccountNotFoundException(accNo);
        acc->withdraw(amount);
    }

    // Transfer between accounts
    void transfer(int fromAcc, int toAcc, double amount) {
        Account* from = findAccount(fromAcc);
        Account* to   = findAccount(toAcc);
        if (!from) throw AccountNotFoundException(fromAcc);
        if (!to)   throw AccountNotFoundException(toAcc);

        from->withdraw(amount);
        to->deposit(amount);
        cout << "Transferred Rs." << amount
             << " from " << fromAcc
             << " to "   << toAcc   << "\n";
    }

    // Apply interest on all savings accounts
    void applyInterestAll() {
        for (auto& acc : accounts) {
            SavingsAccount* s =
                dynamic_cast<SavingsAccount*>(acc.get());
            if (s) s->applyInterest();
        }
    }

    // Display one account
    void displayAccount(int accNo) {
        Account* acc = findAccount(accNo);
        if (!acc) throw AccountNotFoundException(accNo);
        acc->display();
    }

    // Show transaction history
    void showHistory(int accNo) {
        Account* acc = findAccount(accNo);
        if (!acc) throw AccountNotFoundException(accNo);
        acc->showHistory();
    }

    // Display all accounts
    void displayAll() const {
        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }
        cout << "\n====== All Accounts ======\n";
        for (const auto& acc : accounts)
            acc->display();
    }

    // Save to file
    void saveToFile(const string& filename) {
        ofstream file(filename);
        for (const auto& acc : accounts) {
            file << acc->getType()    << ","
                 << acc->getName()    << ","
                 << acc->getAccNo()   << ","
                 << acc->getBalance() << "\n";
        }
        cout << "Data saved to " << filename << "\n";
    }

    // Load from file
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) { cout << "No saved data found.\n"; return; }

        string type, name, line;
        int    accNo;
        double balance;

        while (getline(file, line)) {
            // parse CSV: type,name,accNo,balance
            int c1 = line.find(',');
            int c2 = line.find(',', c1 + 1);
            int c3 = line.find(',', c2 + 1);

            type    = line.substr(0, c1);
            name    = line.substr(c1 + 1, c2 - c1 - 1);
            accNo   = stoi(line.substr(c2 + 1, c3 - c2 - 1));
            balance = stod(line.substr(c3 + 1));

            if (type == "Savings")
                accounts.push_back(
                    make_unique<SavingsAccount>(name, accNo, balance));
            else
                accounts.push_back(
                    make_unique<CurrentAccount>(name, accNo, balance));
        }
        cout << "Data loaded from " << filename << "\n";
    }

    int totalAccounts() const { return accounts.size(); }
};