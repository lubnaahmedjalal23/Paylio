#include <stdio.h>

#include "psp.h"
#include "voice.h"
#include "haptic.h"

int processPSP(Transaction *tx)
{
    printf("\n============================\n");
    printf("PAYMENT SERVICE PROVIDER\n");
    printf("============================\n");

    printf("Provider : %s\n", tx->provider);

    voiceSpeak(VOICE_PROCESSING);
    hapticPlay(HAPTIC_PROCESSING);

    /*
        PSP Authentication Simulation

        In the real ESP32 version this module will:

        - Validate device trust
        - Verify HMAC signature
        - Verify session token
        - Perform risk analysis

        For the simulator we simply approve the request.
    */

    printf("PSP Authentication Successful.\n");

    return 1;
}