#include <iostream>
#include <limits>
#include "Bank.h"
using namespace std;

void showMenu() {
    cout << "\n======= BANKING SYSTEM =======\n";
    cout << "1.  Create Savings Account\n";
    cout << "2.  Create Current Account\n";
    cout << "3.  Deposit\n";
    cout << "4.  Withdraw\n";
    cout << "5.  Transfer\n";
    cout << "6.  View Account\n";
    cout << "7.  Transaction History\n";
    cout << "8.  View All Accounts\n";
    cout << "9.  Apply Interest (Savings)\n";
    cout << "10. Save Data\n";
    cout << "11. Load Data\n";
    cout << "0.  Exit\n";
    cout << "==============================\n";
    cout << "Choice: ";
}

int main() {
    Bank bank("ABC Bank");
    bank.loadFromFile("bank_data.txt");

    int choice;

    do {
        showMenu();
        cin >> choice;

        try {
            if (choice == 1) {
                string name; int accNo; double bal;
                cout << "Name: ";    // bugs come because of usingspace in name now no problem 
                 cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                 getline(cin, name);
                cout << "Acc No: ";  cin >> accNo;
                cout << "Balance: "; cin >> bal;
                bank.createSavings(name, accNo, bal);
            }
            else if (choice == 2) {
                string name; int accNo; double bal;
                cout << "Name: ";   // bugs come because of usingspace in name now no problem 
                 cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                 getline(cin, name);
                cout << "Acc No: ";  cin >> accNo;
                cout << "Balance: "; cin >> bal;
                bank.createCurrent(name, accNo, bal);
            }
            else if (choice == 3) {
                int accNo; double amt;
                cout << "Acc No: "; cin >> accNo;
                cout << "Amount: "; cin >> amt;
                bank.deposit(accNo, amt);
            }
            else if (choice == 4) {
                int accNo; double amt;
                cout << "Acc No: "; cin >> accNo;
                cout << "Amount: "; cin >> amt;
                bank.withdraw(accNo, amt);
            }
            else if (choice == 5) {
                int from, to; double amt;
                cout << "From Acc: "; cin >> from;
                cout << "To Acc: ";   cin >> to;
                cout << "Amount: ";   cin >> amt;
                bank.transfer(from, to, amt);
            }
            else if (choice == 6) {
                int accNo;
                cout << "Acc No: "; cin >> accNo;
                bank.displayAccount(accNo);
            }
            else if (choice == 7) {
                int accNo;
                cout << "Acc No: "; cin >> accNo;
                bank.showHistory(accNo);
            }
            else if (choice == 8) {
                bank.displayAll();
            }
            else if (choice == 9) {
                bank.applyInterestAll();
            }
            else if (choice == 10) {
                bank.saveToFile("bank_data.txt");
            }
            else if (choice == 11) {
                bank.loadFromFile("bank_data.txt");
            }
            else if (choice != 0) {
                cout << "Invalid choice!\n";
            }
        }
        catch (BankException& e) {
            cout << "Bank Error [" << e.getCode()
                 << "]: " << e.what() << "\n";
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 0);

    bank.saveToFile("bank_data.txt");
    cout << "Goodbye!\n";
    return 0;
}