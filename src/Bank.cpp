#include "Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "Constants.h"

using namespace std;

void Bank::loadCustomers(string filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << MSG_ERR_OPEN_CLIENTS;
        return;
    }

    string line;
    getline(file, line);

    while (getline(file, line))
    {
        string name, type, accList;
        stringstream ss(line);

        getline(ss, name, DELIMITER_FIELD);
        getline(ss, type, DELIMITER_FIELD);
        getline(ss, accList, DELIMITER_FIELD);

        vector<int> accs;
        stringstream ss2(accList);
        string x;

        while (getline(ss2, x, DELIMITER_LIST))
        {
            accs.push_back(stoi(x));
        }

        customers.push_back(Customer(name, type, accs));
    }
}

void Bank::loadAccounts(string filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << MSG_ERR_OPEN_ACCOUNTS;
        return;
    }

    string line;
    getline(file, line);

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        string a, r, b;
        stringstream ss(line);

        getline(ss, a, DELIMITER_FIELD);
        getline(ss, r, DELIMITER_FIELD);
        getline(ss, b, DELIMITER_FIELD);

        accounts.push_back(Account(stoi(a), stoi(r), stoll(b)));
    }
}

Account *Bank::find_account(int account_number)
{
    for (auto &a : accounts)
        if (a.account_number == account_number)
            return &a;
    return nullptr;
}

Customer *Bank::find_customer(const string &name)
{
    for (auto &c : customers)
        if (c.name == name)
            return &c;
    return nullptr;
}

bool Bank::owns_account(const Customer &customer, int account_number) const
{
    return find(customer.accounts.begin(), customer.accounts.end(), account_number) != customer.accounts.end();
}

Customer *Bank::find_customer_by_account(int account_number)
{
    for (auto &c : customers)
        if (owns_account(c, account_number))
            return &c;
    return nullptr;
}

Loan *Bank::find_loan(int loan_id)
{
    for (auto &l : loans)
        if (l.loan_id == loan_id)
            return &l;
    return nullptr;
}

long long Bank::installment_amount(const Loan &loan) const
{
    if (loan.paid_count < loan.num_of_payments - 1)
        return loan.amount / loan.num_of_payments;
    return loan.amount - loan.paid_so_far;
}

void Bank::open_account(string client_name, int new_account_number, int interest_rate)
{
    accounts.push_back(Account(new_account_number, interest_rate, INITIAL_BALANCE_ZERO));

    Customer *cust = find_customer(client_name);
    if (cust)
        cust->accounts.push_back(new_account_number);
}

void Bank::open_account_io()
{
    string client_name;
    int new_account_number, interest_rate;
    cin >> client_name >> new_account_number >> interest_rate;
    open_account(client_name, new_account_number, interest_rate);
    cout << MSG_ACCOUNT_CREATED_PART1 << new_account_number << MSG_ACCOUNT_CREATED_PART2 << client_name << "." << endl;
}

bool Bank::transfer_money(int origin_account_number, int dest_account_number, long long amount)
{
    Account *origin = find_account(origin_account_number);
    Account *dest = find_account(dest_account_number);

    if (origin->balance < amount)
        return false;

    origin->balance -= amount;
    dest->balance += amount;
    return true;
}

void Bank::transfer_money_io()
{
    int origin_account_number, dest_account_number;
    long long amount;
    cin >> origin_account_number >> dest_account_number >> amount;

    Customer *origin_client = find_customer_by_account(origin_account_number);
    Customer *dest_client = find_customer_by_account(dest_account_number);
    if (transfer_money(origin_account_number, dest_account_number, amount))
        cout << amount << MSG_TRANSFERRED_SUCCESS << origin_client->name << MSG_TRANSFERRED_TO << dest_client->name << "." << endl;
    else
        cout << MSG_ERR_INSUFFICIENT_BALANCE << endl;
}

int Bank::loyalty_of(const string &name) const
{
    auto it = loyalty_points.find(name);
    return it == loyalty_points.end() ? INITIAL_LOYALTY_POINTS : it->second;
}

bool Bank::has_loan(const Customer &customer) const
{
    for (auto &l : loans)
        if (owns_account(customer, l.account_number))
            return true;
    return false;
}

long long Bank::grant_loan(int loan_id, int account_number, int num_of_payments)
{
    Account *acc = find_account(account_number);
    Customer *cust = find_customer_by_account(account_number);
    if (!acc || !cust)
        return NOT_FOUND_SIGNAL;

    long long loan_amount;
    if (!has_loan(*cust))
        loan_amount = acc->balance / LOAN_DEFAULT_DIVISOR;
    else
    {
        long long last_loan_amount = 0;
        for (auto &l : loans)
            if (owns_account(*cust, l.account_number))
                last_loan_amount = l.amount;

        int p = loyalty_of(cust->name);
        loan_amount = last_loan_amount * (PERCENT + p) / PERCENT;
    }

    loans.push_back(Loan(loan_id, account_number, loan_amount, num_of_payments));
    acc->balance += loan_amount;
    return loan_amount;
}

void Bank::grant_loan_io()
{
    int loan_id, account_number, num_of_payments;
    cin >> loan_id >> account_number >> num_of_payments;

    long long loan_amount = grant_loan(loan_id, account_number, num_of_payments);
    if (loan_amount != NOT_FOUND_SIGNAL)
    {
        cout << MSG_LOAN_GRANTED_PART1 << loan_amount
             << MSG_LOAN_GRANTED_PART2 << find_customer_by_account(account_number)->name << MSG_LOAN_GRANTED_SUCCESS << endl;
    }
}

bool Bank::pay_installment(int loan_id, int account_number, int delay)
{
    Loan *loan = find_loan(loan_id);
    if (!loan || loan->account_number != account_number)
        return false;

    Account *acc = find_account(account_number);
    Customer *cust = find_customer_by_account(account_number);
    if (!acc || !cust)
        return false;

    long long installment = installment_amount(*loan);
    if (acc->balance < installment)
        return false;

    acc->balance -= installment;
    loan->paid_so_far += installment;
    loan->paid_count++;

    long long p_old = loyalty_of(cust->name);
    long long a = (cust->type == CLIENT_TYPE_INDIVIDUAL) ? WEIGHT_INDIVIDUAL : WEIGHT_CORPORATE;

    long long numerator = a * p_old * DELAY_DIVISOR +
                          (WEIGHT_SCALE - a) * (-delay * DELAY_MULTIPLIER + DELAY_OFFSET * DELAY_DIVISOR);
    long long denominator = WEIGHT_SCALE * DELAY_DIVISOR;
    long long p_new = numerator >= 0 ? numerator / denominator : 0;

    loyalty_points[cust->name] = p_new;
    return true;
}

void Bank::pay_installment_io()
{
    int loan_id, account_number, delay;
    cin >> loan_id >> account_number >> delay;

    Loan *loan = find_loan(loan_id);
    long long installment = loan ? installment_amount(*loan) : 0;

    if (pay_installment(loan_id, account_number, delay))
    {
        cout << find_customer_by_account(account_number)->name << MSG_PAID_SUCCESS_PART1
             << installment << MSG_PAID_SUCCESS_PART2 << endl;
    }
    else
        cout << MSG_ERR_PAYING_INSTALLMENT << endl;
}

void Bank::pay_interest()
{
    for (auto &acc : accounts)
        acc.balance += acc.balance * acc.interest_rate / PERCENT;
}

void Bank::pay_interest_io()
{
    pay_interest();

    sort(accounts.begin(), accounts.end(),
         [](const Account &a, const Account &b)
         {
             return a.account_number < b.account_number;
         });

    cout << MSG_INTEREST_PAID;
    for (auto &acc : accounts)
        cout << MSG_NEW_BALANCE_PART1 << acc.account_number
             << MSG_NEW_BALANCE_PART2 << acc.balance << "\n";
}

vector<DebtorInfo> Bank::report_top_debtors_logic(int count)
{
    vector<DebtorInfo> result;

    for (auto &c : customers)
    {
        long long total_remaining = 0;
        int active_loans = 0;
        int largest_loan_id = NOT_FOUND_SIGNAL;
        long long largest_remaining_amount = 0;

        for (auto &loan : loans)
        {
            if (!owns_account(c, loan.account_number))
                continue;

            long long remaining = loan.amount - loan.paid_so_far;
            if (remaining <= 0)
                continue;

            active_loans++;
            total_remaining += remaining;
            if (remaining > largest_remaining_amount ||
                (remaining == largest_remaining_amount && loan.loan_id > largest_loan_id))
            {
                largest_remaining_amount = remaining;
                largest_loan_id = loan.loan_id;
            }
        }

        if (total_remaining > 0)
            result.push_back(DebtorInfo(c.name, total_remaining, active_loans, largest_loan_id, largest_remaining_amount));
    }

    sort(result.begin(), result.end(),
         [](const DebtorInfo &a, const DebtorInfo &b)
         {
             if (a.total_remaining != b.total_remaining)
                 return a.total_remaining > b.total_remaining;
             return a.name < b.name;
         });

    if ((int)result.size() > count)
        result.erase(result.begin() + count, result.end());

    return result;
}

void Bank::report_top_debtors_io()
{
    int count;
    cin >> count;
    vector<DebtorInfo> list = report_top_debtors_logic(count);

    cout << "Top " << count << MSG_TOP_DEBTORS_HEADER;

    int idx = 1;
    for (auto &d : list)
    {
        cout << idx++ << ".\n";
        cout << d.name << "\n";
        cout << MSG_TOTAL_REMAINING << d.total_remaining << "\n";
        cout << MSG_ACTIVE_LOANS << d.active_loans << "\n";
        cout << MSG_LARGEST_LOAN_ID << d.largest_loan_id << "\n";
        cout << MSG_LARGEST_REMAINING << d.largest_remaining_amount << "\n";
    }
}

vector<TrustedClientInfo> Bank::report_top_trusted_clients_logic(int count)
{
    vector<TrustedClientInfo> result;

    for (auto &c : customers)
    {
        int loyalty = loyalty_of(c.name);
        int completed_loans = 0;
        long long total_borrowed = 0;

        for (auto &loan : loans)
        {
            if (!owns_account(c, loan.account_number))
                continue;

            total_borrowed += loan.amount;
            if (loan.paid_so_far >= loan.amount)
                completed_loans++;
        }

        result.push_back(TrustedClientInfo(c.name, loyalty, completed_loans, total_borrowed));
    }

    sort(result.begin(), result.end(),
         [](const TrustedClientInfo &a, const TrustedClientInfo &b)
         {
             if (a.loyalty != b.loyalty)
                 return a.loyalty > b.loyalty;
             return a.name < b.name;
         });

    if ((int)result.size() > count)
        result.erase(result.begin() + count, result.end());

    return result;
}

void Bank::report_top_trusted_clients_io()
{
    int count;
    cin >> count;
    vector<TrustedClientInfo> list = report_top_trusted_clients_logic(count);

    cout << "Top " << count << MSG_TOP_TRUSTED_HEADER;

    int idx = 1;
    for (auto &c : list)
    {
        cout << idx++ << ".\n";
        cout << c.name << "\n";
        cout << MSG_LOYALTY_SCORE << c.loyalty << "\n";
        cout << MSG_COMPLETED_LOANS << c.completed_loans << "\n";
        cout << MSG_TOTAL_BORROWED << c.total_borrowed << "\n";
    }
}
