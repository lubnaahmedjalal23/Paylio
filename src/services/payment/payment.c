#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "payment.h"
#include "payment_engine.h"
#include "state.h"
#include "voice.h"
#include "haptic.h"
#include "session.h"
#include "input.h"


/*--------------------------------------------------*/
/* Character Readback                               */
/*--------------------------------------------------*/

static void speakCharacters(const char *text)
{
    size_t i;

    if(text == NULL)
        return;

    for(i = 0; text[i] != '\0'; i++)
    {
        voiceSpeakChar(text[i]);
    }
}


/*--------------------------------------------------*/
/* Merchant Confirmation                            */
/*--------------------------------------------------*/

static int confirmMerchant(const char *merchant)
{
    int choice;

    printf(
        "\nMerchant UPI : %s\n",
        merchant
    );

    voiceSpeakText(
        "Merchant UPI ID entered."
    );

    speakCharacters(merchant);

    voiceSpeakText(
        "Complete merchant UPI ID."
    );

    voiceSpeakText(merchant);

    voiceSpeakText(
        "Press 1 to confirm the merchant. "
        "Press 2 to enter the merchant again."
    );

    printf("\n");
    printf("1. Confirm Merchant\n");
    printf("2. Enter Merchant Again\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Amount Confirmation                              */
/*--------------------------------------------------*/

static int confirmAmount(float amount)
{
    int choice;

    printf(
        "\nAmount : Rs %.2f\n",
        amount
    );

    voiceSpeakText(
        "Payment amount entered."
    );

    voiceSpeakNumber(amount);

    voiceSpeakText(
        "Rupees."
    );

    voiceSpeakText(
        "Press 1 to confirm the amount. "
        "Press 2 to enter the amount again."
    );

    printf("\n");
    printf("1. Confirm Amount\n");
    printf("2. Enter Amount Again\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Final Payment Confirmation                       */
/*--------------------------------------------------*/

static int confirmPayment(
    const char *merchant,
    float amount
)
{
    int choice;

    printf("\n");
    printf("===============================\n");
    printf("      PAYMENT CONFIRMATION\n");
    printf("===============================\n");

    printf(
        "Merchant : %s\n",
        merchant
    );

    printf(
        "Amount   : Rs %.2f\n",
        amount
    );

    voiceSpeakText(
        "Payment confirmation."
    );

    voiceSpeakText(
        "Merchant."
    );

    voiceSpeakText(merchant);

    voiceSpeakText(
        "Amount."
    );

    voiceSpeakNumber(amount);

    voiceSpeakText(
        "Rupees."
    );

    voiceSpeakText(
        "Press 1 to authorize this payment. "
        "Press 2 to cancel the payment."
    );

    printf("\n");
    printf("1. Authorize Payment\n");
    printf("2. Cancel Payment\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Payment Menu                                    */
/*--------------------------------------------------*/

void paymentMenu(void)
{
    char merchant[64];
    char amountBuffer[64];
    float amount;

    /*--------------------------------------------------*/
    /* Session validation                              */
    /*--------------------------------------------------*/

    if(!sessionIsActive())
    {
        printf("\nSession Expired.\n");

        voiceSpeak(VOICE_SESSION_EXPIRED);
        hapticPlay(HAPTIC_ERROR);

        changeState(STATE_AUTH);

        return;
    }


    /*--------------------------------------------------*/
    /* Payment Menu                                    */
    /*--------------------------------------------------*/

    printf(
        "\n========== PAYMENT ==========\n"
    );

    voiceSpeakText(
        "Payment."
    );


    /*--------------------------------------------------*/
    /* Merchant                                        */
    /*--------------------------------------------------*/

    while(1)
    {
        voiceSpeakText(
            "Please enter the merchant UPI ID."
        );

        if(!inputGetString(
            "\nMerchant UPI : ",
            merchant,
            sizeof(merchant),
            0))
        {
            return;
        }

        if(!validateUPI(merchant))
        {
            printf(
                "\nInvalid Merchant UPI.\n"
            );

            voiceSpeak(VOICE_INVALID_UPI);
            hapticPlay(HAPTIC_ERROR);

            continue;
        }

        if(confirmMerchant(merchant))
        {
            sessionRefresh();
            break;
        }

        voiceSpeak(VOICE_REENTER_MERCHANT);
    }


    /*--------------------------------------------------*/
    /* Amount                                           */
    /*--------------------------------------------------*/

    while(1)
    {
        voiceSpeak(
            VOICE_ENTER_AMOUNT
        );

        if(!inputGetString(
            "\nAmount (Rs): ",
            amountBuffer,
            sizeof(amountBuffer),
            0))
        {
            return;
        }

        char *endptr;

        amount = strtof(
            amountBuffer,
            &endptr
        );

        if(
            endptr == amountBuffer ||
            *endptr != '\0' ||
            amount <= 0
        )
        {
            printf(
                "\nInvalid Amount.\n"
            );

            voiceSpeak(VOICE_INVALID_AMOUNT);
            hapticPlay(HAPTIC_ERROR);

            continue;
        }

        if(confirmAmount(amount))
        {
            sessionRefresh();
            break;
        }

        voiceSpeak(VOICE_REENTER_AMOUNT);
    }


    /*--------------------------------------------------*/
    /* Final Summary                                   */
    /*--------------------------------------------------*/

    printf("\n");
    printf("Merchant : %s\n", merchant);
    printf("Amount   : Rs %.2f\n", amount);


    /*--------------------------------------------------*/
    /* Final Authorization                            */
    /*--------------------------------------------------*/

    if(!confirmPayment(
        merchant,
        amount
    ))
    {
        printf(
            "\nPayment Cancelled.\n"
        );

        voiceSpeak(
            VOICE_PAYMENT_CANCELLED
        );

        hapticPlay(HAPTIC_ERROR);

        changeState(STATE_HOME);

        return;
    }


    /*--------------------------------------------------*/
    /* Final Session Check                             */
    /*--------------------------------------------------*/

    if(!sessionIsActive())
    {
        printf(
            "\nSession Expired.\n"
        );

        voiceSpeak(
            VOICE_SESSION_EXPIRED
        );

        hapticPlay(HAPTIC_ERROR);

        changeState(STATE_AUTH);

        return;
    }


    /*--------------------------------------------------*/
    /* Refresh Session Before Sensitive Operation      */
    /*--------------------------------------------------*/

    sessionRefresh();


    /*
     * IMPORTANT:
     *
     * Do NOT request the fingerprint again here.
     *
     * Fingerprint authentication already established
     * the secure session.
     *
     * The payment now proceeds through:
     *
     * session validation
     * device security
     * merchant verification
     * payment packet
     * PSP authentication
     * cloud authorization
     */

    voiceSpeak(
        VOICE_PROCESSING
    );

    hapticPlay(HAPTIC_SELECT);


    /*--------------------------------------------------*/
    /* Payment Engine                                  */
    /*--------------------------------------------------*/

    processPayment(
        merchant,
        amount
    );


    /*--------------------------------------------------*/
    /* Return Home                                     */
    /*--------------------------------------------------*/

    changeState(STATE_HOME);
}