#include <bits/stdc++.h>

#include "TransferService.h"

using namespace std;

TransferService::TransferService(shared_ptr<AccountRepository> repository) : repository_(move(repository)) {}

void TransferService::transfer(const string& fromNumber, const string& toNumber, double amount) {
    if (fromNumber == toNumber) throw invalid_argument("Cannot transfer to the same account");
    auto from = repository_->findByNumber(fromNumber);
    if (!from) throw runtime_error("Account not found");
    auto to = repository_->findByNumber(toNumber);
    if (!to) throw runtime_error("Account not found");

    from->withdraw(amount);
    to->deposit(amount);

    repository_->save(*from);
    repository_->save(*to);
}
