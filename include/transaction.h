#ifndef TRANSACTION_H
#define TRANSACTION_H

typedef struct
{
    char merchant[64];
    float amount;
    char status[16];

} Transaction;

int saveTransaction(Transaction *tx);

void showTransactions(void);

#endif