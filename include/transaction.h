#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_TEXT 64

typedef enum
{
    TXN_PENDING,
    TXN_SUCCESS,
    TXN_FAILED

} TransactionStatus;

typedef struct
{
    char transactionID[24];

    char timestamp[32];

    char senderName[MAX_TEXT];

    char senderUPI[MAX_TEXT];

    char merchantUPI[MAX_TEXT];

    char provider[32];

    char deviceToken[32];

    char sessionToken[32];

    char signature[65];

    float amount;

    TransactionStatus status;

} Transaction;


/* Creates a unique transaction ID */
void generateTransactionID(char txnID[]);

/* Creates current date & time string */
void generateTimestamp(char timestamp[]);

/* Stores transaction permanently */
int saveTransaction(Transaction *tx);

/* Displays transaction history */
void showTransactions(void);

#endif