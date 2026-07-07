#include <stdio.h>

#include "payment.h"
#include "payment_engine.h"
#include "state.h"

void paymentMenu(void)
{
    char confirm;

    printf("\n========== PAYMENT ==========\n");

    printf("Merchant : ABC Store\n");
    printf("Amount   : Rs 250.00\n");

    printf("\nConfirm Payment (Y/N): ");

    scanf(" %c",&confirm);
    getchar();

    if(confirm=='Y' || confirm=='y')
    {
        processPayment("ABC Store",250);

        changeState(STATE_HOME);
    }
    else
    {
        printf("\nPayment Cancelled\n");

        changeState(STATE_HOME);
    }
}