#pragma once
#include <iostream>
#include <string>
#include "Exceptions.h"
#include "Transaction.h"
using namespace std;

class Account {
protected:
    string                    ownerName;
    int                       accountNo;
    double                    balance;
    TransactionHistory<double>history;     // template history

public:
    Account(string name, int accNo, double initialBalance)
        : ownerName(name), accountNo(accNo), balance(initialBalance) {}

    // Getters
    string getName()    const { return ownerName; }
    int    getAccNo()   const { return accountNo; }
    double getBalance() const { return balance;   }

    // Virtual — overridden in derived classes
    virtual void deposit(double amount) {
        if (amount <= 0) throw InvalidAmountException();
        balance += amount;
        history.addTransaction("Deposit", amount, "2024");
        cout << "Deposited Rs." << amount
             << " | New Balance: Rs." << balance << "\n";
    }

    virtual void withdraw(double amount) {
        if (amount <= 0)    throw InvalidAmountException();
        if (amount > balance) throw InsufficientFundsException(amount);
        balance -= amount;
        history.addTransaction("Withdraw", amount, "2024");
        cout << "Withdrawn Rs." << amount
             << " | New Balance: Rs." << balance << "\n";
    }

    virtual void display() const {
        cout << "\n====== Account Details ======\n";
        cout << "Owner      : " << ownerName  << "\n";
        cout << "Account No : " << accountNo  << "\n";
        cout << "Balance    : Rs." << balance << "\n";
    }

    void showHistory() const {
        history.displayAll();
    }

    // Pure virtual — every account type must implement
    virtual string getType() const = 0;

    virtual ~Account() {}
};