#include "project3.h"
#include <string.h>

int main(int argc, char* argv[]) {

    bank *head_bank = NULL;
    account *head_account = NULL;

    int transaction_ID = fgetc(stdin)-'0';
    fgetc(stdin);

    while (transaction_ID != 1){

        switch (transaction_ID) {
            case 2: new_bank(&head_bank); break;
            case 3: print_bank(head_bank); break;
            case 4: new_account(&head_account); break;
            case 5: print_account(head_account); break;
            case 6: deposit(head_account, head_bank); break;
            case 7: withdrawal(head_account, head_bank); break;
            case 8: close_account(&head_account, &head_bank); break;
            default: break;
        }
        transaction_ID = fgetc(stdin)-'0';
        fgetc(stdin);
    }
}

void new_bank(bank **head) {
    bank *cur;
    cur = (bank *)malloc(sizeof(bank));
    read_bank(cur);
    cur->next = *head;
    *head = cur;
}

void read_bank(bank *cur) {
    cur->bank_name = read_line();
    cur->street_address = read_line();
    cur->city = read_line();
    cur->state = read_line();
    scanf("%d\n",&(cur->zip_code));
    cur->holdings = 0;
}

void print_bank(bank *head) {
    bank *cur;
    char *name = read_line();
    for (cur=head; cur; cur = cur->next) {
        if (strcmp (cur->bank_name, name) == 0) {
            printf("***\n");
            printf("Bank:  %s\n", cur->bank_name);
            printf("Address:  %s, %s, %s  ", cur->street_address, cur->city, cur->state);
            printf("%d\n", cur->zip_code);
            printf("Holdings:  $%.2f\n",cur->holdings);
        }
    }
    free(name);
}

void new_account(account **head) {
    account *cur;
    cur = (account *)malloc(sizeof(account));
    read_account(cur);
    cur->next = *head;
    *head = cur;
}

void read_account(account *cur) {
    cur->last_name = read_line();
    cur->first_name = read_line();
    cur->street_address = read_line();
    cur->city = read_line();
    cur->state = read_line();
    scanf("%d\n",&(cur->zip_code));
    cur->bank_name = read_line();
    scanf("%d\n",&(cur->account_number));
    cur->balance = 0;
}

void print_account(account *head) {
    account *cur;
    int acc_num;
    scanf("%d\n",&acc_num);
    for (cur=head; cur; cur = cur->next) {
        if (cur->account_number == acc_num) {
            printf("***\n");
            printf("Name:  %s, %s\n", cur->last_name,cur->first_name);
            printf("Bank:  %s\n", cur->bank_name);
            printf("Account Number:  %d\n", cur->account_number);
            printf("Address:  %s, %s, %s  ", cur->street_address, cur->city, cur->state);
            printf("%d\n", cur->zip_code);
            printf("Balance:  $%.2f\n",cur->balance);
        }
    }
}

void deposit(account *head_a, bank *head_b) {
    account *cur_a;
    bank *cur_b;
    int acc_num;
    float dep;
    scanf("%d\n",&acc_num);
    for (cur_a=head_a; cur_a; cur_a = cur_a->next) {
        if (cur_a->account_number == acc_num) {
            scanf("%f\n", &dep);
            cur_a->balance += dep;
            break;
        }
    }
    if (cur_a == NULL) {
        return;
    }
    for (cur_b=head_b; cur_b; cur_b = cur_b->next) {
        if (strcmp(cur_b->bank_name, cur_a->bank_name) == 0) {
            cur_b->holdings += dep;
        }
    }
}

void withdrawal(account *head_a, bank *head_b) {
    account *cur_a;
    bank *cur_b;
    int acc_num;
    float wd;
    scanf("%d\n",&acc_num);
    for (cur_a=head_a; cur_a; cur_a = cur_a->next) {
        if (cur_a->account_number == acc_num) {
            scanf("%f\n", &wd);
            cur_a->balance -= wd;
            break;
        }
    }
    
    if (cur_a == NULL) {
        return;
    }
    
    for (cur_b=head_b; cur_b; cur_b = cur_b->next) {
        if (strcmp(cur_b->bank_name, cur_a->bank_name) == 0) {
            cur_b->holdings -= wd;
        }
    }
}

void *close_account(account **head_a, bank **head_b) {

    if (!(head_a) || !(*head_a)) {
        return;
    }
    
    account *cur_a = *head_a, *prev = NULL;
    bank *cur_b; 
    
    int acc_num;
    scanf("%d\n",&acc_num);
    
    while (cur_a != NULL && cur_a->account_number != acc_num){
      prev = cur_a; 
      cur_a = cur_a->next; 
    }
    
    if (cur_a == NULL) return; 
    
    for (cur_b=*head_b; cur_b; cur_b = cur_b->next) {
        if (strcmp(cur_b->bank_name, cur_a->bank_name) == 0) {
            cur_b->holdings -= cur_a->balance;
        }
    }
    
    if (prev != NULL) prev->next = cur_a->next; 
    else *head_a = cur_a->next; 
    
    free(cur_a->last_name);
    free(cur_a->first_name);
    free(cur_a->street_address);
    free(cur_a->city);
    free(cur_a->state);
    free(cur_a->bank_name);
    free(cur_a);
}

char* read_line() {
    char* line = NULL;
    size_t len = 0;
    getline(&line, &len, stdin);
    line[strlen(line)-1] = '\0';
    //line = malloc(100 * sizeof(char));
    //fgets(line, 100, stdin);
    return line;
}