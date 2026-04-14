#pragma once
#include "Account.h"

class SavingsAccount : public Account {
    double interestRate;    // e.g. 0.05 = 5%
    double minBalance;      // minimum balance required

public:
    SavingsAccount(string name, int accNo,
                   double balance, double rate = 0.05)
        : Account(name, accNo, balance),
          interestRate(rate), minBalance(500.0) {}

    // Override withdraw — must maintain min balance
    void withdraw(double amount) override {
        if (amount <= 0)
            throw InvalidAmountException();
        if (balance - amount < minBalance)
            throw BankException(
                "Cannot go below minimum balance of Rs."
                + to_string(minBalance), 105);
        balance -= amount;
        history.addTransaction("Withdraw", amount, "2024");
        cout << "Withdrawn Rs." << amount
             << " | Balance: Rs." << balance << "\n";
    }

    // Add interest to balance
    void applyInterest() {
        double interest = balance * interestRate;
        balance += interest;
        history.addTransaction("Interest", interest, "2024");
        cout << "Interest applied: Rs." << interest
             << " | Balance: Rs." << balance << "\n";
    }

    void display() const override {
        Account::display();
        cout << "Type       : Savings Account\n";
        cout << "Interest   : " << interestRate * 100 << "%\n";
        cout << "Min Balance: Rs." << minBalance << "\n";
        cout << "==============================\n";
    }

    string getType() const override { return "Savings"; }
};