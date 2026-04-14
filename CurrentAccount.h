#pragma once
#include "Account.h"

class CurrentAccount : public Account {
    double overdraftLimit;    // can go negative up to this limit

public:
    CurrentAccount(string name, int accNo,
                   double balance, double overdraft = 10000.0)
        : Account(name, accNo, balance),
          overdraftLimit(overdraft) {}

    // Override withdraw — allows overdraft
    void withdraw(double amount) override {
        if (amount <= 0)
            throw InvalidAmountException();
        if (amount > balance + overdraftLimit)
            throw BankException(
                "Exceeds overdraft limit of Rs."
                + to_string(overdraftLimit), 106);
        balance -= amount;
        history.addTransaction("Withdraw", amount, "2024");
        cout << "Withdrawn Rs." << amount
             << " | Balance: Rs." << balance << "\n";
        if (balance < 0)
            cout << "Warning: Account in overdraft!\n";
    }

    void display() const override {
        Account::display();
        cout << "Type       : Current Account\n";
        cout << "Overdraft  : Rs." << overdraftLimit << "\n";
        cout << "==============================\n";
    }

    string getType() const override { return "Current"; }
};