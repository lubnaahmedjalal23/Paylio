#include <stdio.h>
#include <string.h>
#include <time.h>

#include "transaction.h"

static unsigned long transactionCounter = 1;

/*--------------------------------------------------*/
/* Generate Transaction ID                          */
/* Example : TXN20260710000001                      */
/*--------------------------------------------------*/

void generateTransactionID(char txnID[])
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    sprintf(txnID,
            "TXN%04d%02d%02d%06lu",
            t->tm_year + 1900,
            t->tm_mon + 1,
            t->tm_mday,
            transactionCounter++);

}

/*--------------------------------------------------*/
/* Generate Timestamp                               */
/*--------------------------------------------------*/

void generateTimestamp(char timestamp[])
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    strftime(timestamp,
             32,
             "%d-%m-%Y %H:%M:%S",
             t);
}

/*--------------------------------------------------*/
/* Save Transaction                                 */
/*--------------------------------------------------*/

int saveTransaction(Transaction *tx)
{
    FILE *fp = fopen("transactions.txt","a");

    if(fp==NULL)
        return 0;

    fprintf(fp,
            "%s|%s|%s|%s|%s|%.2f|%s|%s|%d\n",

            tx->transactionID,
            tx->timestamp,
            tx->senderUPI,
            tx->merchantUPI,
            tx->provider,
            tx->amount,
            tx->deviceToken,
            tx->sessionToken,
            tx->status);

    fclose(fp);

    return 1;
}

/*--------------------------------------------------*/
/* Display History                                  */
/*--------------------------------------------------*/

void showTransactions(void)
{
    FILE *fp=fopen("transactions.txt","r");

    char line[512];

    if(fp==NULL)
    {
        printf("\nNo Transactions Found.\n");
        return;
    }

    printf("\n========================================\n");
    printf("        PAYLIO TRANSACTION HISTORY\n");
    printf("========================================\n\n");

    while(fgets(line,sizeof(line),fp))
    {
        printf("%s",line);
    }

    fclose(fp);
}