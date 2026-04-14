#pragma once
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Template transaction — works for any type
template<typename T>
class Transaction {
    string type;      // deposit / withdraw / transfer
    T      amount;
    string date;

public:
    Transaction(string t, T a, string d)
        : type(t), amount(a), date(d) {}

    void display() const {
        cout << "[" << date << "] "
             << type << " : "
             << amount << "\n";
    }

    string getType()  const { return type; }
    T      getAmount()const { return amount; }
};

// Transaction history — stores all transactions
template<typename T>
class TransactionHistory {
    vector<Transaction<T>> history;

public:
    void addTransaction(string type, T amount, string date) {
        history.emplace_back(type, amount, date);
    }

    void displayAll() const {
        if (history.empty()) {
            cout << "No transactions yet.\n";
            return;
        }
        cout << "\n--- Transaction History ---\n";
        for (const auto& t : history)
            t.display();
    }

    int count() const { return history.size(); }
};