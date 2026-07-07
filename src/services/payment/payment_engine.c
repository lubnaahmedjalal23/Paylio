#include <stdio.h>
#include <string.h>

#include "payment_engine.h"
#include "transaction.h"
#include "voice.h"
#include "haptic.h"

int processPayment(const char *merchant, float amount)
{
    char token[32];

    sprintf(token, "PAYLIO-%06d", 123456);

    printf("\n============================\n");
    printf("PAYLIO PAYMENT ENGINE\n");
    printf("============================\n");

    printf("Merchant              : %s\n", merchant);
    printf("Amount                : Rs %.2f\n", amount);

    printf("\nGenerating Device Token...\n");
    printf("%s\n", token);

    printf("Creating Payment Packet...\n");
    printf("Sending to PSP...\n");
    printf("PSP Verification...\n");
    printf("NPCI Routing...\n");
    printf("Bank Approval...\n");
    printf("Merchant Response...\n");

    Transaction tx;

    strcpy(tx.merchant, merchant);
    tx.amount = amount;
    strcpy(tx.status, "SUCCESS");

    saveTransaction(&tx);

    voiceSpeak("Payment Successful");
    hapticLong();

    printf("\nPayment Successful!\n");

    return 1;
}