#include <stdio.h>
#include <stdlib.h>

#include "profile.h"
#include "config.h"
#include "state.h"
#include "voice.h"
#include "input.h"


/*--------------------------------------------------*/
/* Profile Menu                                     */
/*--------------------------------------------------*/

void profileMenu(void)
{
    const Config *cfg = getConfig();

    printf("\n===========================\n");
    printf("          PROFILE\n");
    printf("===========================\n");

    printf("\nName      : %s\n", cfg->username);
    printf("UPI       : %s\n", cfg->upi);
    printf("Provider  : %s\n", cfg->provider);
    printf("Language  : %s\n", cfg->language);

    /*
     * Screenless voice read-back
     */
    voiceSpeakText("Your Paylio profile.");

    voiceSpeakText("Your name is.");
    voiceSpeakText(cfg->username);

    voiceSpeakText("Your UPI ID is.");

    /*
     * Read UPI character by character so that
     * @ is spoken as "at" and . as "dot".
     */
    {
        size_t i;

        for(i = 0; cfg->upi[i] != '\0'; i++)
        {
            voiceSpeakChar(cfg->upi[i]);
        }
    }

    voiceSpeakText("Your payment provider is.");
    voiceSpeakText(cfg->provider);

    voiceSpeakText("Your selected language is.");
    voiceSpeakText(cfg->language);

    voiceSpeakText(
        "Press 0 to go back to Home."
    );

    printf("\n0. Back\n");

    /*
     * Only 0 is accepted.
     */
    while(1)
    {
        char buffer[32];
        char *endptr;
        long choice;

        if(!inputGetString(
            "\nChoice: ",
            buffer,
            sizeof(buffer),
            0))
        {
            return;
        }

        choice = strtol(buffer, &endptr, 10);

        if(*endptr == '\0' && choice == 0)
            break;

        voiceSpeak(VOICE_INVALID_INPUT);

        printf("\nPlease press 0 to go back.\n");
    }

    voiceSpeak(VOICE_GO_BACK);

    changeState(STATE_HOME);
}
