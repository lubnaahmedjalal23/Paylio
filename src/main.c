#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "logger.h"
#include "config.h"
#include "boot.h"
#include "state.h"
#include "build_config.h"
#include "session.h"
#include "voice.h"
#include "haptic.h"

int main(void)
{
    srand((unsigned)time(NULL));
    loggerInit();
    
   /* #if DEVELOPMENT_MODE 
   every single time the program starts, it deletes config.cfg before calling:

    remove("config.cfg");
    remove("transactions.txt");

    #endif */

    logMessage("Paylio Boot Started");

    configInit();

    const Config *cfg = getConfig();

    printf("\n===== CONFIG =====\n");
    printf("User        : %s\n", cfg->username);
    printf("UPI         : %s\n", cfg->upi);
    printf("Provider    : %s\n", cfg->provider);
    printf("DeviceToken : %s\n", cfg->deviceToken);
    printf("==================\n\n");

    bootSystem();

    while(getState() != STATE_SHUTDOWN)
{
    if(!sessionIsActive() &&
       getState() != STATE_AUTH &&
       getState() != STATE_SETUP)
    {
        printf("\n============================\n");
        printf("SESSION EXPIRED\n");
        printf("============================\n");

        voiceSpeak(VOICE_SESSION_EXPIRED);

        hapticPlay(HAPTIC_ERROR);

        changeState(STATE_AUTH);
    }

    runCurrentState();
}

    logMessage("System Shutdown");

    return 0;
}