#ifndef DATACLASSES_H
#define DATACLASSES_H

#include <string>
#include <vector>
#include "Constants.h"

using namespace std;

class Account
{
public:
    int account_number;
    int interest_rate;
    int balance;

    Account(int num, int rate, int bal)
        : account_number(num), interest_rate(rate), balance(bal) {}
};

class Customer
{
public:
    string name;
    string type;
    vector<int> accounts;

    Customer(string n, string t, vector<int> a)
        : name(n), type(t), accounts(a) {}
};

class Loan
{
public:
    int loan_id;
    int account_number;
    int amount;
    int num_of_payments;
    int paid_count;
    int paid_so_far;

    Loan(int id, int acc, int amt, int num)
        : loan_id(id), account_number(acc), amount(amt),
          num_of_payments(num), paid_count(INITIAL_PAID_COUNT), paid_so_far(INITIAL_PAID_SO_FAR) {}
};

class DebtorInfo
{
public:
    string name;
    int total_remaining;
    int active_loans;
    int largest_loan_id;
    int largest_remaining_amount;

    DebtorInfo(string n, int t, int a, int lid, int lrem)
        : name(n), total_remaining(t), active_loans(a),
          largest_loan_id(lid), largest_remaining_amount(lrem) {}
};

class TrustedClientInfo
{
public:
    string name;
    int loyalty;
    int completed_loans;
    int total_borrowed;

    TrustedClientInfo(string n, int l, int c, int t)
        : name(n), loyalty(l), completed_loans(c), total_borrowed(t) {}
};

#endif