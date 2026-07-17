#include <stdio.h>
#include <string.h>

#include "payment_engine.h"
#include "transaction.h"
#include "voice.h"
#include "haptic.h"
#include "config.h"
#include "session.h"
#include "psp.h"
#include "payment_packet_builder.h"
#include "cloud_service.h"

int validateUPI(const char *upi)
{
    char *at;

    if(strlen(upi) < 5)
        return 0;

    at = strchr(upi, '@');

    if(at == NULL)
        return 0;

    if(at == upi)
        return 0;

    if(*(at + 1) == '\0')
        return 0;

    return 1;
}

int processPayment(const char *merchant, float amount)
{
    const Config *cfg = getConfig();

    /* Prevent self-payment */
    if(strcmp(cfg->upi, merchant) == 0)
{
    printf("\n====================================\n");
    printf("SELF PAYMENT NOT ALLOWED\n");
    printf("====================================\n");
    printf("You cannot send money to your own UPI ID.\n");

    voiceSpeak(VOICE_INVALID_UPI);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

    printf("\n============================\n");
    printf("PAYLIO PAYMENT ENGINE\n");
    printf("============================\n");

    printf("Merchant              : %s\n", merchant);
    printf("Amount                : Rs %.2f\n", amount);

    printf("\nLoading Device Information...\n");

    printf("User                 : %s\n", cfg->username);
    printf("Sender UPI           : %s\n", cfg->upi);
    printf("Provider             : %s\n", cfg->provider);
    printf("Device Token         : %s\n", cfg->deviceToken);

    voiceSpeak(VOICE_PROCESSING);

    char response[512];

/* Verify Merchant First */
printf("\nChecking Merchant...\n");

if(!cloudVerifyMerchant(merchant, response))
{
    printf("\nUnable to contact Paylio Cloud.\n");

    voiceSpeak(VOICE_PAYMENT_FAILED);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

if(strstr(response, "MERCHANT_NOT_FOUND"))
{
    printf("\nMerchant Not Found.\n");

    voiceSpeak(VOICE_INVALID_UPI);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

printf("Merchant Verified.\n");

/* Now Build Transaction */
printf("\nCreating Transaction...\n");
printf("Building Payment Packet...\n");

Transaction tx;
PaymentPacket packet;

/* Build Payment Packet */
buildPaymentPacket(
        &packet,
        merchant,
        amount);

/* Build Transaction */
generateTransactionID(tx.transactionID);
generateTimestamp(tx.timestamp);

strcpy(tx.senderName, cfg->username);
strcpy(tx.senderUPI, cfg->upi);
strcpy(tx.merchantUPI, merchant);
strcpy(tx.provider, cfg->provider);
strcpy(tx.deviceToken, cfg->deviceToken);
strcpy(tx.sessionToken, sessionGetToken());
strcpy(tx.signature, packet.signature);

tx.amount = amount;
tx.status = TXN_PENDING;

/* PSP Authentication */
if(!processPSP(&tx))
{
    printf("\nPSP Authentication Failed.\n");

    tx.status = TXN_FAILED;

    saveTransaction(&tx);

    voiceSpeak(VOICE_PAYMENT_FAILED);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

    /* Send Payment to Cloud */

if(!cloudSendPayment(&tx, response))
{
    printf("\nUnable to contact Paylio Cloud.\n");

    tx.status = TXN_FAILED;

    saveTransaction(&tx);

    voiceSpeak(VOICE_PAYMENT_FAILED);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

printf("\n========== CLOUD RESPONSE ==========\n");
printf("%s\n", response);
printf("====================================\n");

if(strstr(response, "INSUFFICIENT_FUNDS"))
{
    printf("\nInsufficient Balance.\n");

    tx.status = TXN_FAILED;

    saveTransaction(&tx);

    voiceSpeak(VOICE_PAYMENT_FAILED);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

if(strstr(response, "SUCCESS") == NULL)
{
    printf("\nPayment Failed.\n");

    tx.status = TXN_FAILED;

    saveTransaction(&tx);

    voiceSpeak(VOICE_PAYMENT_FAILED);
    hapticPlay(HAPTIC_ERROR);

    return 0;
}

/* Cloud Approved */
tx.status = TXN_SUCCESS;

saveTransaction(&tx);

voiceSpeak(VOICE_PAYMENT_APPROVED);
hapticPlay(HAPTIC_NOTIFICATION);

voiceSpeak(VOICE_PAYMENT_SUCCESS);
hapticPlay(HAPTIC_AUTH_SUCCESS);

printf("\nPayment Successful!\n");

return 1;

}