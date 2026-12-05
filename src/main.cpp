#include <iostream>
#include "Bank.h"
#include "Constants.h"

using namespace std;

void command_handler(Bank &bank)
{
    string command;
    while (cin >> command)
    {
        if (command == CMD_OPEN_ACCOUNT)
            bank.open_account_io();
        else if (command == CMD_TRANSFER_MONEY)
            bank.transfer_money_io();
        else if (command == CMD_GRANT_LOAN)
            bank.grant_loan_io();
        else if (command == CMD_PAY_INSTALLMENT)
            bank.pay_installment_io();
        else if (command == CMD_PAY_INTEREST)
            bank.pay_interest_io();
        else if (command == CMD_REPORT)
        {
            cin >> command;
            if (command == CMD_TOP_DEBTORS)
                bank.report_top_debtors_io();
            else if (command == CMD_TOP_TRUSTED_CLIENTS)
                bank.report_top_trusted_clients_io();
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc < REQUIRED_ARGS)
    {
        cerr << MSG_USAGE << endl;
        return 1;
    }

    Bank bank;
    bank.loadCustomers(argv[CLIENTS_FILE_ARG]);
    bank.loadAccounts(argv[ACCOUNTS_FILE_ARG]);
    command_handler(bank);
    return 0;
}
