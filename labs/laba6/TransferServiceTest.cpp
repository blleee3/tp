#include <bits/stdc++.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "BankAccount.h"
#include "TransferService.h"

using namespace std;
using testing::_;
using testing::Ref;
using testing::Return;

class MockAccountRepository : public AccountRepository {
public:
    MOCK_METHOD(shared_ptr<BankAccount>, findByNumber, (const string& accountNumber), (override));
    MOCK_METHOD(void, save, (const BankAccount& account), (override));
};

class TransferServiceTest : public testing::Test {
protected:
    shared_ptr<MockAccountRepository> repository = make_shared<MockAccountRepository>();
    TransferService service{repository};

    shared_ptr<BankAccount> from = make_shared<BankAccount>("ACC-001", 500.0);
    shared_ptr<BankAccount> to = make_shared<BankAccount>("ACC-002", 100.0);
};

TEST_F(TransferServiceTest, TransferSuccess) {
    EXPECT_CALL(*repository, findByNumber("ACC-001")).WillOnce(Return(from));
    EXPECT_CALL(*repository, findByNumber("ACC-002")).WillOnce(Return(to));
    EXPECT_CALL(*repository, save(Ref(*from))).Times(1);
    EXPECT_CALL(*repository, save(Ref(*to))).Times(1);

    service.transfer("ACC-001", "ACC-002", 200.0);

    EXPECT_DOUBLE_EQ(from->getBalance(), 300.0);
    EXPECT_DOUBLE_EQ(to->getBalance(), 300.0);
}

TEST_F(TransferServiceTest, SourceAccountNotFound) {
    EXPECT_CALL(*repository, findByNumber("ACC-001")).WillOnce(Return(nullptr));
    EXPECT_CALL(*repository, findByNumber("ACC-002")).Times(0);
    EXPECT_CALL(*repository, save(_)).Times(0);

    EXPECT_THROW(service.transfer("ACC-001", "ACC-002", 200.0), runtime_error);
}

TEST_F(TransferServiceTest, TargetAccountNotFound) {
    EXPECT_CALL(*repository, findByNumber("ACC-001")).WillOnce(Return(from));
    EXPECT_CALL(*repository, findByNumber("ACC-002")).WillOnce(Return(nullptr));
    EXPECT_CALL(*repository, save(_)).Times(0);

    EXPECT_THROW(service.transfer("ACC-001", "ACC-002", 200.0), runtime_error);
    EXPECT_DOUBLE_EQ(from->getBalance(), 500.0);
}

TEST_F(TransferServiceTest, InsufficientFunds) {
    EXPECT_CALL(*repository, findByNumber("ACC-001")).WillOnce(Return(from));
    EXPECT_CALL(*repository, findByNumber("ACC-002")).WillOnce(Return(to));
    EXPECT_CALL(*repository, save(_)).Times(0);

    EXPECT_THROW({
        try {
            service.transfer("ACC-001", "ACC-002", 1000.0);
        } catch (const invalid_argument& e) {
            EXPECT_STREQ("Insufficient funds", e.what());
            throw;
        }
    }, invalid_argument);

    EXPECT_DOUBLE_EQ(from->getBalance(), 500.0);
    EXPECT_DOUBLE_EQ(to->getBalance(), 100.0);
}

TEST_F(TransferServiceTest, InvalidAmountThrows) {
    EXPECT_CALL(*repository, findByNumber("ACC-001")).WillRepeatedly(Return(from));
    EXPECT_CALL(*repository, findByNumber("ACC-002")).WillRepeatedly(Return(to));
    EXPECT_CALL(*repository, save(_)).Times(0);

    EXPECT_THROW(service.transfer("ACC-001", "ACC-002", 0.0), invalid_argument);
    EXPECT_THROW(service.transfer("ACC-001", "ACC-002", -50.0), invalid_argument);

    EXPECT_DOUBLE_EQ(from->getBalance(), 500.0);
    EXPECT_DOUBLE_EQ(to->getBalance(), 100.0);
}

TEST_F(TransferServiceTest, SameAccountThrows) {
    EXPECT_CALL(*repository, findByNumber(_)).Times(0);
    EXPECT_CALL(*repository, save(_)).Times(0);

    EXPECT_THROW(service.transfer("ACC-001", "ACC-001", 100.0), invalid_argument);
}
