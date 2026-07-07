#include <stdio.h>

#include "transaction.h"

int saveTransaction(Transaction *tx)
{
    FILE *fp = fopen("transactions.txt","a");

    if(fp==NULL)
        return 0;

    fprintf(fp,"%s|%.2f|%s\n",
            tx->merchant,
            tx->amount,
            tx->status);

    fclose(fp);

    return 1;
}

void showTransactions(void)
{
    FILE *fp=fopen("transactions.txt","r");

    char line[128];

    if(fp==NULL)
    {
        printf("\nNo Transactions.\n");
        return;
    }

    printf("\n====== HISTORY ======\n\n");

    while(fgets(line,sizeof(line),fp))
    {
        printf("%s",line);
    }

    fclose(fp);
}