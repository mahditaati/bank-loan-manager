#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

using namespace std;

const int REQUIRED_ARGS = 3;
const int CLIENTS_FILE_ARG = 1;
const int ACCOUNTS_FILE_ARG = 2;
const string MSG_USAGE = "Usage: ./UTBank <clients file> <accounts file>";
const char DELIMITER_FIELD = ',';
const char DELIMITER_LIST = ';';

const string CLIENT_TYPE_INDIVIDUAL = "Individual";

const string CMD_OPEN_ACCOUNT = "open_account";
const string CMD_TRANSFER_MONEY = "transfer_money";
const string CMD_GRANT_LOAN = "grant_loan";
const string CMD_PAY_INSTALLMENT = "pay_installment";
const string CMD_PAY_INTEREST = "pay_interest";
const string CMD_REPORT = "report";
const string CMD_TOP_DEBTORS = "top_debtors";
const string CMD_TOP_TRUSTED_CLIENTS = "top_trusted_clients";

const string MSG_ERR_OPEN_CLIENTS = "Cannot open clients file!\n";
const string MSG_ERR_OPEN_ACCOUNTS = "Cannot open accounts file!\n";
const string MSG_ACCOUNT_CREATED_PART1 = "An account with account number ";
const string MSG_ACCOUNT_CREATED_PART2 = " was created and assigned to ";
const string MSG_TRANSFERRED_SUCCESS = " transferred successfully from ";
const string MSG_TRANSFERRED_TO = " to ";
const string MSG_ERR_INSUFFICIENT_BALANCE = "Insufficient balance.";
const string MSG_LOAN_GRANTED_PART1 = "A ";
const string MSG_LOAN_GRANTED_PART2 = " loan granted to ";
const string MSG_LOAN_GRANTED_SUCCESS = " successfully.";
const string MSG_PAID_SUCCESS_PART1 = " successfully paid ";
const string MSG_PAID_SUCCESS_PART2 = " for one installment.";
const string MSG_ERR_PAYING_INSTALLMENT = "Error paying installment.";
const string MSG_INTEREST_PAID = "Interest paid successfully, new balances:\n";
const string MSG_NEW_BALANCE_PART1 = "New balance of ";
const string MSG_NEW_BALANCE_PART2 = " = ";
const string MSG_TOP_DEBTORS_HEADER = " debtors report:\n";
const string MSG_TOTAL_REMAINING = "Total Remaining Debt: ";
const string MSG_ACTIVE_LOANS = "Number of Active Loans: ";
const string MSG_LARGEST_LOAN_ID = "Largest Loan ID: ";
const string MSG_LARGEST_REMAINING = "Largest Loan Remaining Amount: ";
const string MSG_TOP_TRUSTED_HEADER = " trusted clients report:\n";
const string MSG_LOYALTY_SCORE = "Loyalty Score: ";
const string MSG_COMPLETED_LOANS = "Number of Completed Loans: ";
const string MSG_TOTAL_BORROWED = "Total Borrowed Amount: ";

const int INITIAL_BALANCE_ZERO = 0;
const int INITIAL_PAID_COUNT = 0;
const int INITIAL_PAID_SO_FAR = 0;
const int LOAN_DEFAULT_DIVISOR = 2;
const int INITIAL_LOYALTY_POINTS = 0;
const int NOT_FOUND_SIGNAL = -1;
const double LOYALTY_PERCENTAGE_DIVISOR = 100.0;
const int INTEREST_PERCENTAGE_DIVISOR = 100;

const double WEIGHT_INDIVIDUAL = 0.1;
const double WEIGHT_OTHER = 0.2;
const double DELAY_DIVISOR = 60.0;
const double DELAY_MULTIPLIER = 100.0;
const double DELAY_OFFSET = 50.0;

#endif