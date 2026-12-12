#include <bits/stdc++.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "BankAccount.h"

using namespace std;

BankAccount::BankAccount(const string& accountNumber, double balance)
    : accountNumber_(accountNumber), balance_(balance) {
    if (balance < 0) throw invalid_argument("Balance cannot be negative");
}

void BankAccount::deposit(double amount) {
    if (amount <= 0) throw invalid_argument("Amount must be positive");
    balance_ += amount;
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0) throw invalid_argument("Amount must be positive");
    if (amount > balance_) throw invalid_argument("Insufficient funds");
    balance_ -= amount;
}

double BankAccount::getBalance() const {return balance_;}

string BankAccount::getAccountNumber() const {return accountNumber_;}

TEST(BankAccountCreateTest, DefaultBalanceIsZero) {
    BankAccount account("ACC-001");

    EXPECT_EQ(account.getAccountNumber(), "ACC-001");
    EXPECT_DOUBLE_EQ(account.getBalance(), 0.0);
}

TEST(BankAccountCreateTest, CorrectInitialBalance) {
    BankAccount account("ACC-001", 250.5);

    EXPECT_DOUBLE_EQ(account.getBalance(), 250.5);
}

TEST(BankAccountCreateTest, NegativeInitialBalanceThrows) {
    EXPECT_THROW(BankAccount("ACC-001", -100.0), invalid_argument);
}

class BankAccountTest : public testing::Test {
protected:
    BankAccount account{"ACC-001", 100.0};
};

TEST_F(BankAccountTest, DepositSuccess) {
    account.deposit(50.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 150.0);
}

TEST_F(BankAccountTest, DepositZeroThrows) {
    EXPECT_THROW(account.deposit(0.0), invalid_argument);
    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}

TEST_F(BankAccountTest, DepositNegativeThrows) {
    EXPECT_THROW(account.deposit(-20.0), invalid_argument);
    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}

TEST_F(BankAccountTest, WithdrawSuccess) {
    account.withdraw(30.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 70.0);
}

TEST_F(BankAccountTest, WithdrawWholeBalance) {
    account.withdraw(100.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 0.0);
}

TEST_F(BankAccountTest, WithdrawMoreThanBalanceThrows) {
    EXPECT_THROW({
        try {
            account.withdraw(150.0);
        } catch (const invalid_argument& e) {
            EXPECT_STREQ("Insufficient funds", e.what());
            throw;
        }
    }, invalid_argument);

    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}

TEST_F(BankAccountTest, WithdrawZeroThrows) {
    EXPECT_THROW(account.withdraw(0.0), invalid_argument);
    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}

TEST_F(BankAccountTest, WithdrawNegativeThrows) {
    EXPECT_THROW(account.withdraw(-10.0), invalid_argument);
    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}

TEST_F(BankAccountTest, BalanceAfterSeveralOperations) {
    account.deposit(200.0);
    account.withdraw(50.0);
    account.deposit(25.5);
    account.withdraw(75.5);

    EXPECT_DOUBLE_EQ(account.getBalance(), 200.0);
}

int main(int argc, char** argv) {
    testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
