#include <stdio.h>
#include <string.h>

#include "auth.h"
#include "security.h"
#include "state.h"
#include "voice.h"
#include "haptic.h"
#include "session.h"
#include "fingerprint.h"
#include "config.h"

void authenticateUser(void)
{
    char fingerprint[64];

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

        if(fgets(fingerprint, sizeof(fingerprint), stdin) == NULL)
        {
            printf("\nInput error.\n");
            return;
        }

        fingerprint[strcspn(fingerprint, "\n")] = '\0';

        if(fingerprintVerify(fingerprint))
        {
            /*
             * Session creation is handled entirely by sessionStart().
             *
             * sessionStart():
             *  1. Generates a unique session token
             *  2. Creates the local session
             *  3. Sends SESSION_STARTED to Paylio Cloud
             */
            sessionStart();

            /*
             * Do NOT call networkStartSession() here.
             * sessionStart() already contacts Paylio Cloud.
             */

            if(sessionIsActive())
            {
                printf("\nSecure Session Active.\n");

                printf("\nAuthentication Successful\n");

                printf("Session : %s\n", sessionGetToken());

                voiceSpeak(VOICE_AUTH_SUCCESS);

                hapticPlay(HAPTIC_AUTH_SUCCESS);

                changeState(STATE_HOME);

                return;
            }

            /*
             * If the cloud/local session could not be established,
             * do not enter Home.
             */
            printf("\nUnable to create secure session.\n");

            voiceSpeak(VOICE_AUTH_FAILED);

            hapticPlay(HAPTIC_ERROR);

            return;
        }

        voiceSpeak(VOICE_AUTH_FAILED);

        hapticPlay(HAPTIC_ERROR);
    }
}