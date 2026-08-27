#include <stdio.h>
#include <string.h>
#include <time.h>

#include "transaction.h"
#include "voice.h"
#include "haptic.h"
#include "input.h"


static unsigned long transactionCounter = 1;


/*--------------------------------------------------*/
/* Generate Transaction ID                          */
/* Example : TXN20260710000001                      */
/*--------------------------------------------------*/

void generateTransactionID(char txnID[])
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    if(t == NULL)
    {
        strcpy(txnID, "TXN00000000000000");
        return;
    }

    sprintf(
        txnID,
        "TXN%04d%02d%02d%06lu",
        t->tm_year + 1900,
        t->tm_mon + 1,
        t->tm_mday,
        transactionCounter++
    );
}


/*--------------------------------------------------*/
/* Generate Timestamp                               */
/*--------------------------------------------------*/

void generateTimestamp(char timestamp[])
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    if(t == NULL)
    {
        strcpy(timestamp, "Unknown");
        return;
    }

    strftime(
        timestamp,
        32,
        "%d-%m-%Y %H:%M:%S",
        t
    );
}


/*--------------------------------------------------*/
/* Save Transaction                                 */
/*--------------------------------------------------*/

int saveTransaction(Transaction *tx)
{
    FILE *fp;

    if(tx == NULL)
        return 0;

    fp = fopen("transactions.txt", "a");

    if(fp == NULL)
        return 0;

    fprintf(
        fp,
        "%s|%s|%s|%s|%s|%.2f|%s|%s|%d\n",

        tx->transactionID,
        tx->timestamp,
        tx->senderUPI,
        tx->merchantUPI,
        tx->provider,
        tx->amount,
        tx->deviceToken,
        tx->sessionToken,
        tx->status
    );

    fclose(fp);

    return 1;
}


/*--------------------------------------------------*/
/* Read Transaction Status                          */
/*--------------------------------------------------*/

static const char *getStatusText(int status)
{
    switch(status)
    {
        case TXN_SUCCESS:
            return "SUCCESS";

        case TXN_FAILED:
            return "FAILED";

        case TXN_PENDING:
            return "PENDING";

        default:
            return "UNKNOWN";
    }
}


/*--------------------------------------------------*/
/* Speak One Transaction                            */
/*--------------------------------------------------*/

static void speakTransaction(
    const char *txnID,
    const char *timestamp,
    const char *sender,
    const char *merchant,
    const char *provider,
    float amount,
    int status
)
{
    char text[256];

    voiceSpeakText("Transaction details.");

    /*
     * Transaction ID
     */
    voiceSpeakText("Transaction ID.");

    voiceSpeakText(txnID);

    /*
     * Date and time
     */
    voiceSpeakText("Date and time.");

    voiceSpeakText(timestamp);

    /*
     * Sender
     */
    voiceSpeakText("Sender UPI.");

    voiceSpeakText(sender);

    /*
     * Merchant
     */
    voiceSpeakText("Merchant UPI.");

    voiceSpeakText(merchant);

    /*
     * Provider
     */
    voiceSpeakText("Payment provider.");

    voiceSpeakText(provider);

    /*
     * Amount
     */
    voiceSpeakText("Amount.");

    voiceSpeakNumber(amount);

    /*
     * Status
     */
    snprintf(
        text,
        sizeof(text),
        "Transaction status is %s.",
        getStatusText(status)
    );

    voiceSpeakText(text);
}


/*--------------------------------------------------*/
/* Display / Navigate Transaction History            */
/*--------------------------------------------------*/

void showTransactions(void)
{
    FILE *fp;

    char txnID[40];
    char timestamp[40];
    char sender[64];
    char merchant[64];
    char provider[32];
    char deviceToken[40];
    char sessionToken[40];

    float amount;
    int status;

    int found = 0;
    int choice;


    fp = fopen("transactions.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Transactions Found.\n");

        voiceSpeakText(
            "There are no transactions in your history."
        );

        hapticPlay(HAPTIC_ERROR);

        return;
    }


    /*
     * Read transactions one by one.
     *
     * We intentionally do not display the device token
     * and session token to the user. Those are security
     * fields and do not belong in accessible transaction
     * history.
     */
    while(fscanf(
        fp,
        "%39[^|]|%39[^|]|%63[^|]|%63[^|]|%31[^|]|%f|%39[^|]|%39[^|]|%d\n",
        txnID,
        timestamp,
        sender,
        merchant,
        provider,
        &amount,
        deviceToken,
        sessionToken,
        &status
    ) == 9)
    {
        found = 1;

        printf(
            "\n================================================\n"
        );

        printf(
            "          TRANSACTION HISTORY\n"
        );

        printf(
            "================================================\n"
        );

        printf(
            "\nTransaction ID : %s\n",
            txnID
        );

        printf(
            "Date & Time    : %s\n",
            timestamp
        );

        printf(
            "Sender         : %s\n",
            sender
        );

        printf(
            "Merchant       : %s\n",
            merchant
        );

        printf(
            "Provider       : %s\n",
            provider
        );

        printf(
            "Amount         : Rs %.2f\n",
            amount
        );

        printf(
            "Status         : %s\n",
            getStatusText(status)
        );

        printf(
            "\n------------------------------------------------\n"
        );


        /*
         * Voice read-back
         */
        speakTransaction(
            txnID,
            timestamp,
            sender,
            merchant,
            provider,
            amount,
            status
        );


        /*
         * Navigation
         *
         * 1 = next transaction
         * 0 = back to Home
         */
        voiceSpeakText(
            "Press 1 for the next transaction. "
            "Press 0 to go back."
        );

        printf(
            "\n1. Next Transaction\n"
        );

        printf(
            "0. Back\n"
        );

        choice = inputGetSelection(0, 1);


        if(choice == 0)
        {
            voiceSpeak(
                VOICE_GO_BACK
            );

            fclose(fp);

            return;
        }

        /*
         * choice == 1
         *
         * Continue reading the next transaction.
         */
    }


    fclose(fp);


    /*--------------------------------------------------*/
    /* No transactions were successfully read          */
    /*--------------------------------------------------*/

    if(!found)
    {
        printf(
            "\nNo Transactions Found.\n"
        );

        voiceSpeakText(
            "There are no transactions in your history."
        );

        return;
    }


    /*--------------------------------------------------*/
    /* End of history                                  */
    /*--------------------------------------------------*/

    printf(
        "\n================================================\n"
    );

    printf(
        "       END OF TRANSACTION HISTORY\n"
    );

    printf(
        "================================================\n"
    );

    voiceSpeakText(
        "You have reached the end of your transaction history."
    );

    voiceSpeakText(
        "Press 0 to go back."
    );

    printf(
        "\n0. Back\n"
    );

    /*
     * Only 0 is accepted here.
     *
     * inputGetSelection() will continue asking until
     * the user gives the valid value.
     */
    while(1)
    {
        choice = inputGetSelection(0, 0);

        if(choice == 0)
            break;
    }

    voiceSpeak(
        VOICE_GO_BACK
    );
}

