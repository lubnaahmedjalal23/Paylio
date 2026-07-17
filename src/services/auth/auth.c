#include <stdio.h>
#include <string.h>

#include "auth.h"
#include "security.h"
#include "state.h"
#include "voice.h"
#include "haptic.h"
#include "session.h"
#include "fingerprint.h"
#include "network.h"
#include "config.h"

void authenticateUser(void)
{
    char fingerprint[64];
    char response[512];

    voiceSpeak(VOICE_PLACE_FINGER);

    while(1)
    {
        printf("\n============================\n");
        printf("AUTHENTICATION\n");
        printf("============================\n");

        if(fingerprintIsLocked())
        {
            printf("\nAuthentication disabled.\n");
            printf("Please wait before trying again.\n");

            voiceSpeak(VOICE_DEVICE_LOCKED);

            changeState(STATE_SHUTDOWN);

            return;
        }

        printf("Place Finger : ");

        fgets(fingerprint, sizeof(fingerprint), stdin);

        fingerprint[strcspn(fingerprint, "\n")] = '\0';

        if(fingerprintVerify(fingerprint))
        {
            /* Generate Session */
            sessionStart();

            printf("\nCreating Secure Session...\n");

            /* Notify Cloud */

            networkConnect();

            if(networkStartSession(

                sessionGetToken(),

                getConfig()->upi,

                getConfig()->deviceToken,

                response

            ))
            {
                printf("Cloud Session Created.\n");
            }
            else
            {
                printf("Unable to create cloud session.\n");
            }

            networkDisconnect();

            printf("\nAuthentication Successful\n");

            printf("Session : %s\n", sessionGetToken());

            voiceSpeak(VOICE_AUTH_SUCCESS);

            hapticPlay(HAPTIC_AUTH_SUCCESS);

            changeState(STATE_HOME);

            return;
        }

        voiceSpeak(VOICE_AUTH_FAILED);

        hapticPlay(HAPTIC_ERROR);
    }
}