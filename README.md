Exceptions.h     →  Custom exception hierarchy
                    BankException → base
                    InsufficientFunds, InvalidAmount etc → derived

Transaction.h    →  Template class
                    Works for double, int, any type

Account.h        →  Encapsulation — balance protected
                    Virtual functions — deposit/withdraw
                    Pure virtual getType() — abstract class

SavingsAccount   →  Inheritance from Account
                    Override withdraw — min balance rule
                    Extra feature — applyInterest()

CurrentAccount   →  Inheritance from Account
                    Override withdraw — overdraft allowed

Bank.h           →  STL   vector<unique_ptr<Account>>
                    dynamic_cast — check account type
                    File handling — save/load CSV
                    Polymorphism — base pointer calls right method

main.cpp         →  Ties everything together
                    try/catch for all operations

