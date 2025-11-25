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
    vector<Customer> customers;
    vector<Account> accounts;
    vector<Loan> loans;
    map<string, int> loyalty_points;

    void loadCustomers(string filename);
    void loadAccounts(string filename);
    bool open_account(string client_name, int new_account_number, int interest_rate);
    void open_account_io();
    bool transfer_money(int origin_account_number, int dest_account_number, int amount);
    string get_client_name_by_account(int account_number);
    void transfer_money_io();
    bool grant_loan(int loan_id, int account_number, int num_of_payments);
    void grant_loan_io();
    bool pay_installment(int loan_id, int account_number, int delay);
    void pay_installment_io();
    void pay_interest();
    void pay_interest_io();
    vector<DebtorInfo> report_top_debtors_logic(int count);
    void report_top_debtors_io();
    vector<TrustedClientInfo> report_top_trusted_clients_logic(int count);
    void report_top_trusted_clients_io();
};

#endif