#pragma once

#include <bits/stdc++.h>

using namespace std;

class BankAccount {
public:
    BankAccount(const string& accountNumber, double balance = 0.0);

    void deposit(double amount);
    void withdraw(double amount);
    double getBalance() const;
    string getAccountNumber() const;

private:
    string accountNumber_;
    double balance_;
};
