#ifndef BANK_H
#define BANK_H

#include <vector>
#include <map>
#include <string>
#include "DataClasses.h"

using namespace std;

class Bank
{
public:
    void loadCustomers(string filename);
    void loadAccounts(string filename);
    void open_account_io();
    void transfer_money_io();
    void grant_loan_io();
    void pay_installment_io();
    void pay_interest_io();
    void report_top_debtors_io();
    void report_top_trusted_clients_io();

private:
    vector<Customer> customers;
    vector<Account> accounts;
    vector<Loan> loans;
    map<string, int> loyalty_points;

    Account *find_account(int account_number);
    Customer *find_customer(const string &name);
    Customer *find_customer_by_account(int account_number);
    Loan *find_loan(int loan_id);
    bool owns_account(const Customer &customer, int account_number) const;
    long long installment_amount(const Loan &loan) const;
    int loyalty_of(const string &name) const;
    bool has_loan(const Customer &customer) const;

    void open_account(string client_name, int new_account_number, int interest_rate);
    bool transfer_money(int origin_account_number, int dest_account_number, long long amount);
    long long grant_loan(int loan_id, int account_number, int num_of_payments);
    bool pay_installment(int loan_id, int account_number, int delay);
    void pay_interest();
    vector<DebtorInfo> report_top_debtors_logic(int count);
    vector<TrustedClientInfo> report_top_trusted_clients_logic(int count);
};

#endif
