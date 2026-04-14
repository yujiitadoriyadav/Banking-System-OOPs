// Custom exception hierarchy
//  BankException → base
//  InsufficientFunds, InvalidAmount etc → derived

#pragma once
#include <stdexcept>
#include <string>
using namespace std;

// Base bank exception
class BankException : public exception {
    string message;
    int    code;
public:
    BankException(string msg, int c) : message(msg), code(c) {}
    const char* what() const noexcept override { return message.c_str(); }
    int getCode() const { return code; }
};

class InsufficientFundsException : public BankException {
public:
    InsufficientFundsException(double amount)
        : BankException("Insufficient funds! Tried to withdraw: "
                        + to_string(amount), 101) {}
};

class InvalidAmountException : public BankException {
public:
    InvalidAmountException()
        : BankException("Invalid amount! Must be greater than 0.", 102) {}
};

class AccountNotFoundException : public BankException {
public:
    AccountNotFoundException(int accNo)
        : BankException("Account not found: " + to_string(accNo), 103) {}
};

class DuplicateAccountException : public BankException {
public:
    DuplicateAccountException(int accNo)
        : BankException("Account already exists: " + to_string(accNo), 104) {}
};