#include <stdio.h>

#include "history.h"
#include "transaction.h"
#include "state.h"

void historyMenu(void)
{
    printf("\n===========================\n");
    printf("   TRANSACTION HISTORY\n");
    printf("===========================\n");

    showTransactions();

    printf("\nPress ENTER to return...");
    getchar();

    changeState(STATE_HOME);
}