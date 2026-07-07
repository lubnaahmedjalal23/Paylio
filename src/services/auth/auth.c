#include <stdio.h>
#include <string.h>

#include "auth.h"
#include "security.h"
#include "state.h"
#include "voice.h"
#include "haptic.h"

void authenticateUser(void)
{
    char fingerprint[64];

    int attempts = 3;

    voiceSpeak("Authentication");

    while(attempts>0)
    {
        printf("\n============================\n");
        printf("AUTHENTICATION\n");
        printf("============================\n");

        printf("Fingerprint : ");

        fgets(fingerprint,sizeof(fingerprint),stdin);

        fingerprint[strcspn(fingerprint,"\n")] = '\0';

        if(verifyFingerprint(fingerprint))
        {
            printf("\nAuthentication Successful\n");

            voiceSpeak("Authentication Successful");

            hapticLong();

            changeState(STATE_HOME);

            return;
        }

        attempts--;

        hapticError();

        printf("\nIncorrect Fingerprint\n");

        printf("Attempts Left : %d\n",attempts);
    }

    printf("\nDevice Locked\n");

    voiceSpeak("Device Locked");

    changeState(STATE_SHUTDOWN);
}