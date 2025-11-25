#include "Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include "Constants.h"

using namespace std;

void Bank::loadCustomers(string filename)
{
    ifstream file(filename);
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
        cout << MSG_ERR_OPEN_ACCOUNTS;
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

        accounts.push_back(Account(stoi(a), stoi(r), stoi(b)));
    }
}

bool Bank::open_account(string client_name, int new_account_number, int interest_rate)
{
    Account a(new_account_number, interest_rate, INITIAL_BALANCE_ZERO);

    accounts.push_back(a);

    for (auto &c : customers)
        if (c.name == client_name)
            c.accounts.push_back(new_account_number);
    return true;

    return false;
}

void Bank::open_account_io()
{
    string client_name;
    int new_account_number, interest_rate;
    cin >> client_name >> new_account_number >> interest_rate;
    if (open_account(client_name, new_account_number, interest_rate))
    {
        cout << MSG_ACCOUNT_CREATED_PART1 << new_account_number << MSG_ACCOUNT_CREATED_PART2 << client_name << "." << endl;
    }
}

bool Bank::transfer_money(int origin_account_number, int dest_account_number, int amount)
{
    Account *origin = nullptr;
    Account *dest = nullptr;

    for (auto &acc : accounts)
    {
        if (acc.account_number == origin_account_number)
            origin = &acc;
        if (acc.account_number == dest_account_number)
            dest = &acc;
    }

    if (origin->balance < amount)
        return false;

    origin->balance -= amount;
    dest->balance += amount;
    return true;
}

string Bank::get_client_name_by_account(int account_number)
{
    for (auto &c : customers)
    {
        for (auto acc : c.accounts)
            if (acc == account_number)
                return c.name;
    }
    return "";
}

void Bank::transfer_money_io()
{
    int origin_account_number, dest_account_number, amount;
    cin >> origin_account_number >> dest_account_number >> amount;
    string origin_client_name, dest_client_name;
    origin_client_name = get_client_name_by_account(origin_account_number);
    dest_client_name = get_client_name_by_account(dest_account_number);
    if (transfer_money(origin_account_number, dest_account_number, amount))
        cout << amount << MSG_TRANSFERRED_SUCCESS << origin_client_name << MSG_TRANSFERRED_TO << dest_client_name << ".";
    else
        cout << MSG_ERR_INSUFFICIENT_BALANCE;
}

bool Bank::grant_loan(int loan_id, int account_number, int num_of_payments)
{
    Account *acc = nullptr;
    Customer *cust = nullptr;

    for (auto &a : accounts)
    {
        if (a.account_number == account_number)
        {
            acc = &a;
            break;
        }
    }
    if (!acc)
        return false;

    for (auto &c : customers)
    {
        for (int x : c.accounts)
        {
            if (x == account_number)
            {
                cust = &c;
                break;
            }
        }
        if (cust)
            break;
    }
    if (!cust)
        return false;

    int loan_amount;

    if (loans.empty() || loyalty_points.find(cust->name) == loyalty_points.end())
    {

        loan_amount = acc->balance / LOAN_DEFAULT_DIVISOR;

        loyalty_points[cust->name] = INITIAL_LOYALTY_POINTS;
    }
    else
    {

        int last_loan_amount = NOT_FOUND_SIGNAL;

        for (auto &l : loans)
        {
            if (l.account_number == account_number ||
                find(cust->accounts.begin(), cust->accounts.end(), l.account_number) != cust->accounts.end())
            {
                last_loan_amount = l.amount;
            }
        }

        if (last_loan_amount < 0)
        {
            loan_amount = acc->balance / LOAN_DEFAULT_DIVISOR;
        }
        else
        {
            int p = loyalty_points[cust->name];
            loan_amount = floor(last_loan_amount * (1 + p / LOYALTY_PERCENTAGE_DIVISOR));
        }
    }

    loans.push_back(Loan(loan_id, account_number, loan_amount, num_of_payments));

    acc->balance += loan_amount;

    return true;
}

void Bank::grant_loan_io()
{
    int loan_id, account_number, num_of_payments;
    cin >> loan_id >> account_number >> num_of_payments;

    string client_name = "";
    for (auto &c : customers)
    {
        for (int x : c.accounts)
        {
            if (x == account_number)
            {
                client_name = c.name;
                break;
            }
        }
        if (!client_name.empty())
            break;
    }

    int before_count = loans.size();

    if (grant_loan(loan_id, account_number, num_of_payments))
    {

        int loan_amount = 0;

        if (loans.size() == before_count + 1)
        {
            loan_amount = loans.back().amount;
        }

        cout << MSG_LOAN_GRANTED_PART1 << loan_amount
             << MSG_LOAN_GRANTED_PART2 << client_name << MSG_LOAN_GRANTED_SUCCESS;
    }
}

bool Bank::pay_installment(int loan_id, int account_number, int delay)
{
    Loan *loan = nullptr;
    for (auto &l : loans)
    {
        if (l.loan_id == loan_id)
        {
            loan = &l;
            break;
        }
    }
    if (!loan)
        return false;

    if (loan->account_number != account_number)
        return false;

    Account *acc = nullptr;
    for (auto &a : accounts)
    {
        if (a.account_number == account_number)
        {
            acc = &a;
            break;
        }
    }
    if (!acc)
        return false;

    Customer *cust = nullptr;
    for (auto &c : customers)
    {
        for (int x : c.accounts)
        {
            if (x == account_number)
            {
                cust = &c;
                break;
            }
        }
        if (cust)
            break;
    }
    if (!cust)
        return false;

    int installment;
    if (loan->paid_count < loan->num_of_payments - 1)
    {
        installment = loan->amount / loan->num_of_payments;
    }
    else
    {
        installment = loan->amount - loan->paid_so_far;
    }

    if (acc->balance < installment)
        return false;

    acc->balance -= installment;
    loan->paid_so_far += installment;
    loan->paid_count++;

    int Pold = loyalty_points[cust->name];

    double a = (cust->type == CLIENT_TYPE_INDIVIDUAL) ? WEIGHT_INDIVIDUAL : WEIGHT_OTHER;
    double term = ((-delay) / DELAY_DIVISOR) * DELAY_MULTIPLIER + DELAY_OFFSET;

    int Pnew = floor(a * Pold + (1 - a) * term);
    if (Pnew < 0)
        Pnew = 0;

    loyalty_points[cust->name] = Pnew;

    return true;
}

void Bank::pay_installment_io()
{
    int loan_id, account_number, delay;
    cin >> loan_id >> account_number >> delay;

    int installment = 0;
    for (auto &l : loans)
    {
        if (l.loan_id == loan_id)
        {
            if (l.paid_count < l.num_of_payments - 1)
                installment = l.amount / l.num_of_payments;
            else
                installment = l.amount - l.paid_so_far;
            break;
        }
    }

    string client_name = "";
    for (auto &c : customers)
    {
        for (int x : c.accounts)
        {
            if (x == account_number)
            {
                client_name = c.name;
                break;
            }
        }
        if (!client_name.empty())
            break;
    }

    if (pay_installment(loan_id, account_number, delay))
    {
        cout << client_name << MSG_PAID_SUCCESS_PART1
             << installment << MSG_PAID_SUCCESS_PART2;
    }
    else
        {
            cout << MSG_ERR_PAYING_INSTALLMENT;
        }
    }

    void Bank::pay_interest()
    {
        for (auto &acc : accounts)
        {
            int new_balance = acc.balance + (acc.balance * acc.interest_rate) / INTEREST_PERCENTAGE_DIVISOR;

            acc.balance = new_balance;
        }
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
        {
            cout << MSG_NEW_BALANCE_PART1 << acc.account_number
                 << MSG_NEW_BALANCE_PART2 << acc.balance << "\n";
        }
    }

    vector<DebtorInfo> Bank::report_top_debtors_logic(int count)
    {
        vector<DebtorInfo> result;

        for (auto &c : customers)
        {
            int total_remaining = 0;
            int active_loans = 0;
            int largest_loan_id = -1;
            int largest_remaining_amount = 0;

            for (auto &loan : loans)
            {
                for (int acc : c.accounts)
                {
                    if (loan.account_number == acc)
                    {
                        int remaining = loan.amount - loan.paid_so_far;
                        if (remaining > 0)
                        {
                            active_loans++;
                            total_remaining += remaining;

                            if (remaining > largest_remaining_amount ||
                                (remaining == largest_remaining_amount && loan.loan_id < largest_loan_id))
                            {
                                largest_remaining_amount = remaining;
                                largest_loan_id = loan.loan_id;
                            }
                        }
                    }
                }
            }

            if (total_remaining > 0)
            {
                result.push_back(DebtorInfo(c.name, total_remaining, active_loans, largest_loan_id, largest_remaining_amount));
            }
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
            cout << idx++ << ". " << "\n";
            cout << d.name << "\n";
            cout << MSG_TOTAL_REMAINING << d.total_remaining << "\n";
            cout << MSG_ACTIVE_LOANS << d.active_loans << "\n";
            cout << MSG_LARGEST_LOAN_ID << d.largest_loan_id << "\n";
            cout << MSG_LARGEST_REMAINING
                 << d.largest_remaining_amount << "\n";
        }
    }

    vector<TrustedClientInfo> Bank::report_top_trusted_clients_logic(int count)
    {
        vector<TrustedClientInfo> result;

        for (auto &c : customers)
        {
            int loyalty = 0;
            if (loyalty_points.find(c.name) != loyalty_points.end())
                loyalty = loyalty_points[c.name];

            int completed_loans = 0;
            int total_borrowed = 0;

            for (auto &loan : loans)
            {
                for (int acc : c.accounts)
                {
                    if (loan.account_number == acc)
                    {
                        total_borrowed += loan.amount;
                        if (loan.paid_so_far >= loan.amount)
                            completed_loans++;
                    }
                }
            }

            result.push_back(
                TrustedClientInfo(
                    c.name,
                    loyalty,
                    completed_loans,
                    total_borrowed));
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