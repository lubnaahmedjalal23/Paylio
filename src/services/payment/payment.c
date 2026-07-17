#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "payment.h"
#include "payment_engine.h"
#include "state.h"
#include "voice.h"
#include "haptic.h"
#include "session.h"

void paymentMenu(void)
{
    char merchant[64];
    float amount;
    char confirm;

    /* Session must still be valid */
    if(!sessionIsActive())
    {
        printf("\nSession Expired.\n");

        voiceSpeak(VOICE_SESSION_EXPIRED);

        hapticPlay(HAPTIC_ERROR);

        changeState(STATE_AUTH);

        return;
    }

    printf("\n========== PAYMENT ==========\n");

    int attempts = 3;

    while(attempts > 0)
    {
        voiceSpeak(VOICE_ENTER_MERCHANT);

        printf("Merchant UPI : ");

        fgets(merchant, sizeof(merchant), stdin);

        merchant[strcspn(merchant, "\n")] = '\0';

        if(validateUPI(merchant))
        {
            sessionRefresh();
            break;
        }

        attempts--;

        printf("\nInvalid Merchant UPI.\n");

        printf("Attempts Left : %d\n", attempts);

        voiceSpeak(VOICE_INVALID_UPI);

        hapticPlay(HAPTIC_ERROR);
    }

    if(attempts == 0)
    {
        printf("\nToo many invalid attempts.\n");
        printf("Returning Home...\n");

        changeState(STATE_HOME);

        return;
    }

    while(1)
    {
        voiceSpeak(VOICE_ENTER_AMOUNT);

        printf("Amount (Rs): ");

        if(scanf("%f", &amount) == 1 && amount > 0)
        {
            while(getchar() != '\n');

            sessionRefresh();

            break;
        }

        while(getchar() != '\n');

        printf("Invalid Amount.\n");

        voiceSpeak(VOICE_INVALID_AMOUNT);

        hapticPlay(HAPTIC_ERROR);
    }

    printf("\n");
    printf("Merchant : %s\n", merchant);
    printf("Amount   : Rs %.2f\n", amount);

    while(1)
    {
        voiceSpeak(VOICE_CONFIRM_PAYMENT);

        printf("\nConfirm Payment (Y/N): ");

        scanf(" %c", &confirm);

        while(getchar() != '\n');

        confirm = toupper(confirm);

        if(confirm == 'Y' || confirm == 'N')
        {
            sessionRefresh();
            break;
        }

        printf("Please enter only Y or N.\n");

        voiceSpeak(VOICE_INVALID_INPUT);

        hapticPlay(HAPTIC_ERROR);
    }

    if(confirm == 'Y')
    {
        if(!sessionIsActive())
        {
            printf("\nSession Expired.\n");

            voiceSpeak(VOICE_SESSION_EXPIRED);

            hapticPlay(HAPTIC_ERROR);

            changeState(STATE_AUTH);

            return;
        }

        sessionRefresh();

        voiceSpeak(VOICE_PLACE_FINGER);

        hapticPlay(HAPTIC_SELECT);

        processPayment(merchant, amount);
    }
    else
    {
        printf("\nPayment Cancelled\n");

        voiceSpeak(VOICE_PAYMENT_CANCELLED);

        hapticPlay(HAPTIC_ERROR);
    }

    changeState(STATE_HOME);
}