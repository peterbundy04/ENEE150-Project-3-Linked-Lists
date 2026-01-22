#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct banks {
    char* bank_name;
    char* street_address;
    char* city;
    char* state;
    int zip_code;
    float holdings;
    struct banks *next;
} bank;

typedef struct accounts {
    char* last_name;
    char* first_name;
    char* street_address;
    char* city;
    char* state;
    int zip_code;
    char* bank_name;
    int account_number;
    float balance;
    struct accounts *next;
} account;

void new_bank(bank **);
void read_bank(bank *);
void print_bank(bank *);

void new_account(account **);
void read_account(account *);
void print_account(account *);

void deposit(account *, bank *);
void withdrawal(account *, bank *);

void *close_account(account **, bank **);

char* read_line();