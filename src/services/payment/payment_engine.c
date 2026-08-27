#include <stdio.h>
#include <string.h>

#include "payment_engine.h"
#include "transaction.h"
#include "voice.h"
#include "haptic.h"
#include "config.h"
#include "session.h"
#include "state.h"
#include "psp.h"
#include "payment_packet_builder.h"
#include "cloud_service.h"


/*--------------------------------------------------*/
/* UPI Validation                                   */
/*--------------------------------------------------*/

int validateUPI(const char *upi)
{
    const char *at;

    if(upi == NULL)
        return 0;

    if(strlen(upi) < 5)
        return 0;

    at = strchr(upi, '@');

    if(at == NULL)
        return 0;

    /* Nothing before @ */
    if(at == upi)
        return 0;

    /* Nothing after @ */
    if(*(at + 1) == '\0')
        return 0;

    return 1;
}


/*--------------------------------------------------*/
/* Payment Failure Helper                           */
/*--------------------------------------------------*/

static int paymentFailure(
    Transaction *tx,
    const char *consoleMessage,
    const char *voiceMessage
)
{
    if(consoleMessage != NULL)
    {
        printf("\n%s\n", consoleMessage);
    }

    if(tx != NULL)
    {
        tx->status = TXN_FAILED;
        saveTransaction(tx);
    }

    if(voiceMessage != NULL)
    {
        voiceSpeakText(voiceMessage);
    }

    hapticPlay(HAPTIC_ERROR);

    return 0;
}


/*--------------------------------------------------*/
/* Process Payment                                  */
/*--------------------------------------------------*/

int processPayment(
    const char *merchant,
    float amount
)
{
    const Config *cfg = getConfig();

    char response[512];

    Transaction tx;
    PaymentPacket packet;


    /*--------------------------------------------------*/
    /* Basic Validation                                */
    /*--------------------------------------------------*/

    if(merchant == NULL || strlen(merchant) == 0)
    {
        return paymentFailure(
            NULL,
            "Invalid merchant.",
            "Payment failed. Invalid merchant."
        );
    }

    if(amount <= 0)
    {
        return paymentFailure(
            NULL,
            "Invalid payment amount.",
            "Payment failed. Invalid payment amount."
        );
    }


    /*--------------------------------------------------*/
    /* Session Validation                              */
    /*--------------------------------------------------*/

    if(!sessionIsActive())
    {
        printf("\nSecure session is not active.\n");

        voiceSpeak(
            VOICE_SESSION_EXPIRED
        );

        hapticPlay(
            HAPTIC_ERROR
        );

        return 0;
    }


    /*--------------------------------------------------*/
    /* Prevent Self Payment                            */
    /*--------------------------------------------------*/

    if(strcmp(cfg->upi, merchant) == 0)
    {
        printf("\n====================================\n");
        printf("SELF PAYMENT NOT ALLOWED\n");
        printf("====================================\n");

        printf(
            "You cannot send money to your own UPI ID.\n"
        );

        voiceSpeakText(
            "Payment failed. "
            "You cannot send money to your own UPI ID."
        );

        hapticPlay(
            HAPTIC_ERROR
        );

        return 0;
    }


    /*--------------------------------------------------*/
    /* Payment Engine Header                           */
    /*--------------------------------------------------*/

    printf("\n============================\n");
    printf("PAYLIO PAYMENT ENGINE\n");
    printf("============================\n");

    printf(
        "Merchant              : %s\n",
        merchant
    );

    printf(
        "Amount                : Rs %.2f\n",
        amount
    );


    /*--------------------------------------------------*/
    /* Device Information                             */
    /*--------------------------------------------------*/

    printf("\nLoading Device Information...\n");

    printf(
        "User                 : %s\n",
        cfg->username
    );

    printf(
        "Sender UPI           : %s\n",
        cfg->upi
    );

    printf(
        "Provider             : %s\n",
        cfg->provider
    );

    printf(
        "Device Token         : %s\n",
        cfg->deviceToken
    );

    voiceSpeak(
        VOICE_PROCESSING
    );


    /*--------------------------------------------------*/
    /* Merchant Verification                          */
    /*--------------------------------------------------*/

    printf("\nChecking Merchant...\n");

    if(!cloudVerifyMerchant(
        merchant,
        response
    ))
    {
        return paymentFailure(
            NULL,
            "Unable to contact Paylio Cloud.",
            "Payment failed. "
            "Unable to contact Paylio Cloud."
        );
    }


    /*--------------------------------------------------*/
    /* Merchant Not Found                              */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "MERCHANT_NOT_FOUND"
    ) != NULL)
    {
        return paymentFailure(
            NULL,
            "Merchant Not Found.",
            "Payment failed. "
            "Merchant not found."
        );
    }


    /*--------------------------------------------------*/
    /* Other Merchant Verification Failure             */
    /*--------------------------------------------------*/

    if(
        strstr(response, "SUCCESS") == NULL &&
        strstr(response, "MERCHANT_VERIFIED") == NULL
    )
    {
        return paymentFailure(
            NULL,
            "Merchant verification failed.",
            "Payment failed. "
            "Merchant verification failed."
        );
    }

    printf("Merchant Verified.\n");


    /*--------------------------------------------------*/
    /* Create Transaction                              */
    /*--------------------------------------------------*/

    printf("\nCreating Transaction...\n");
    printf("Building Payment Packet...\n");


    /*--------------------------------------------------*/
    /* Build Payment Packet                            */
    /*--------------------------------------------------*/

    buildPaymentPacket(
        &packet,
        merchant,
        amount
    );


    /*--------------------------------------------------*/
    /* Generate Transaction Information                */
    /*--------------------------------------------------*/

    generateTransactionID(
        tx.transactionID
    );

    generateTimestamp(
        tx.timestamp
    );


    strcpy(
        tx.senderName,
        cfg->username
    );

    strcpy(
        tx.senderUPI,
        cfg->upi
    );

    strcpy(
        tx.merchantUPI,
        merchant
    );

    strcpy(
        tx.provider,
        cfg->provider
    );

    strcpy(
        tx.deviceToken,
        cfg->deviceToken
    );

    strcpy(
        tx.sessionToken,
        sessionGetToken()
    );

    strcpy(
        tx.signature,
        packet.signature
    );

    tx.amount = amount;

    tx.status = TXN_PENDING;


    /*--------------------------------------------------*/
    /* PSP Authentication                              */
    /*--------------------------------------------------*/

    if(!processPSP(&tx))
    {
        return paymentFailure(
            &tx,
            "PSP Authentication Failed.",
            "Payment failed. "
            "Payment service authentication failed."
        );
    }


    /*--------------------------------------------------*/
    /* Send Payment to Cloud                           */
    /*--------------------------------------------------*/

    if(!cloudSendPayment(
        &tx,
        response
    ))
    {
        return paymentFailure(
            &tx,
            "Unable to contact Paylio Cloud.",
            "Payment failed. "
            "Unable to contact Paylio Cloud."
        );
    }


    /*--------------------------------------------------*/
    /* Cloud Response                                  */
    /*--------------------------------------------------*/

    printf("\n========== CLOUD RESPONSE ==========\n");

    printf(
        "%s\n",
        response
    );

    printf("====================================\n");


    /*--------------------------------------------------*/
    /* Insufficient Funds                              */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "INSUFFICIENT_FUNDS"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Insufficient Balance.",
            "Payment failed. "
            "Insufficient balance."
        );
    }


    /*--------------------------------------------------*/
    /* Merchant Not Found                              */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "MERCHANT_NOT_FOUND"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Merchant Not Found.",
            "Payment failed. "
            "Merchant not found."
        );
    }


    /*--------------------------------------------------*/
    /* Invalid UPI                                     */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "INVALID_UPI"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Invalid UPI ID.",
            "Payment failed. "
            "The UPI ID is invalid."
        );
    }


    /*--------------------------------------------------*/
    /* PSP Rejection                                   */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "PSP_REJECTED"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Payment service rejected the transaction.",
            "Payment failed. "
            "The payment service rejected the transaction."
        );
    }


    /*--------------------------------------------------*/
    /* Account Blocked                                 */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "ACCOUNT_BLOCKED"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Payment account is blocked.",
            "Payment failed. "
            "The payment account is blocked."
        );
    }


    /*--------------------------------------------------*/
    /* Device Not Trusted                              */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "DEVICE_NOT_TRUSTED"
    ) != NULL)
    {
        return paymentFailure(
            &tx,
            "Paylio device is not trusted.",
            "Payment failed. "
            "This Paylio device is not trusted."
        );
    }


    /*--------------------------------------------------*/
    /* Session Expired                                 */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "SESSION_EXPIRED"
    ) != NULL)
    {
        tx.status = TXN_FAILED;

        saveTransaction(
            &tx
        );

        printf(
            "\nSecure session expired.\n"
        );

        voiceSpeakText(
            "Payment failed. "
            "Your secure session has expired. "
            "Please authenticate again."
        );

        hapticPlay(
            HAPTIC_ERROR
        );

        changeState(
            STATE_AUTH
        );

        return 0;
    }


    /*--------------------------------------------------*/
    /* Generic Cloud Rejection                         */
    /*--------------------------------------------------*/

    if(strstr(
        response,
        "SUCCESS"
    ) == NULL)
    {
        return paymentFailure(
            &tx,
            "Payment Failed.",
            "Payment failed. "
            "The payment service rejected the transaction."
        );
    }


    /*--------------------------------------------------*/
    /* Payment Successful                             */
    /*--------------------------------------------------*/

    tx.status = TXN_SUCCESS;

    saveTransaction(
        &tx
    );

    voiceSpeak(
        VOICE_PAYMENT_APPROVED
    );

    hapticPlay(
        HAPTIC_NOTIFICATION
    );

    voiceSpeak(
        VOICE_PAYMENT_SUCCESS
    );

    hapticPlay(
        HAPTIC_AUTH_SUCCESS
    );

    printf(
        "\nPayment Successful!\n"
    );

    return 1;
}