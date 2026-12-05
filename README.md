# Bank Loan Manager

[![build](https://github.com/mahditaati/bank-loan-manager/actions/workflows/build.yml/badge.svg)](https://github.com/mahditaati/bank-loan-manager/actions/workflows/build.yml)

A command-line bank system in C++20 (UTBank). Clients and accounts are loaded from CSV files,
then commands open accounts, transfer money, grant loans, pay installments and monthly interest.
It was an assignment of the Advanced Programming course at the University of Tehran (Fall 2025).

## Features

- Individual and corporate clients, each with several accounts
- Money transfer with a balance check
- Loans: the first loan is half of the account balance, later loans grow from the client's
  last loan by their loyalty score: `new = old * (1 + p / 100)`
- Installments: equal parts, the last one pays the rest. Paying early raises the loyalty
  score and paying late lowers it:
  `p = a * p_old + (1 - a) * (-delay / 60 * 100 + 50)`, with `a = 0.1` for individuals and `0.2` for corporates
- Monthly interest for all accounts
- Reports: top debtors and top trusted clients

All amounts are whole numbers and are rounded down.

## Build and run

Requires `g++` with C++20 and `make`.

```bash
make
./UTBank csv/clients.csv csv/accounts.csv
```

Commands are read from standard input, one per line. Run the tests with:

```bash
make test
```

## Commands

```text
open_account <client> <account number> <interest rate>
transfer_money <from account> <to account> <amount>
grant_loan <loan id> <account number> <number of installments>
pay_installment <loan id> <account number> <delay in days>
pay_interest
report top_debtors <count>
report top_trusted_clients <count>
```

## Example

```text
grant_loan 1 101 3
A 500 loan granted to Sara successfully.
pay_installment 1 101 -30
Sara successfully paid 166 for one installment.
report top_trusted_clients 1
Top 1 trusted clients report:
1.
Sara
Loyalty Score: 95
Number of Completed Loans: 0
Total Borrowed Amount: 500
```

## Input files

- `clients.csv`: `Name,Type,AccountNumbers` where type is `Individual` or `Corporate`
  and account numbers are separated by `;`
- `accounts.csv`: `AccountNumber,InterestRate,Balance`

## Design

- `Account`, `Customer` and `Loan` hold the data.
- `Bank` loads the files, runs the commands and builds the reports. Each command has a
  logic method and an `_io` method that reads the input and prints the result.

## Project structure

```text
src/      source code
csv/      sample clients and accounts
tests/    test inputs and expected outputs (tests/01 is from the course)
Makefile
```

## License

MIT, see `LICENSE`. It covers my code only, not `tests/01`, which is from the course.
