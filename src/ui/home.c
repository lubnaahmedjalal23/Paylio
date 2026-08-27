#include <stdio.h>

#include "home.h"
#include "state.h"
#include "session.h"
#include "voice.h"
#include "input.h"


void homeMenu(void)
{
    int choice;

    printf("\n");
    printf("========== HOME ==========\n");
    printf("1. Make Payment\n");
    printf("2. Profile\n");
    printf("3. Settings\n");
    printf("4. Transaction History\n");
    printf("5. Shutdown\n");

    /*
     * Home must always be completely read whenever
     * the user arrives here.
     */
    voiceSpeak(VOICE_HOME_OPTIONS);

    choice = inputGetSelection(1, 5);

    switch(choice)
    {
        case 1:
            voiceSpeak(VOICE_PAYMENT);
            changeState(STATE_PAYMENT);
            break;

        case 2:
            voiceSpeak(VOICE_PROFILE);
            changeState(STATE_PROFILE);
            break;

        case 3:
            voiceSpeak(VOICE_SETTINGS);
            changeState(STATE_SETTINGS);
            break;

        case 4:
            voiceSpeak(VOICE_HISTORY);
            changeState(STATE_HISTORY);
            break;

        case 5:
            voiceSpeak(VOICE_GOODBYE);
            sessionEnd();
            changeState(STATE_SHUTDOWN);
            break;

        default:
            voiceSpeak(VOICE_INVALID_INPUT);
            break;
    }
}