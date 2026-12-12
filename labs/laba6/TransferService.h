#pragma once

#include <bits/stdc++.h>

#include "BankAccount.h"

using namespace std;

class AccountRepository {
public:
    virtual ~AccountRepository() = default;

    virtual shared_ptr <BankAccount> findByNumber(const string& accountNumber) = 0;
    virtual void save(const BankAccount& account) = 0;
};

class TransferService {
public:
    explicit TransferService(shared_ptr <AccountRepository> repository);

    void transfer(const string& fromNumber, const string& toNumber, double amount);

private:
    shared_ptr <AccountRepository> repository_;
};
