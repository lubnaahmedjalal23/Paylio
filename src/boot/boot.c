#include <stdio.h>

#include "boot.h"
#include "ui.h"
#include "config.h"
#include "state.h"
#include "fingerprint.h"

void bootSystem(void)
{
    printf("Powering ON Paylio...\n");
    printf("Initializing System...\n");
    printf("Loading Drivers...\n");
    printf("Loading Services...\n\n");

    showWelcomeScreen();

    const Config *cfg = getConfig();

    printf("\n===== CONFIG =====\n");
printf("Initialized : %d\n", cfg->initialized);
printf("User        : %s\n", cfg->username);
printf("UPI         : %s\n", cfg->upi);
printf("Provider    : %s\n", cfg->provider);
printf("DeviceToken : %s\n", cfg->deviceToken);
printf("==================\n\n");
    if(cfg->initialized)
    {
        printf("Existing Paylio device detected.\n");

        /* Load saved fingerprint into RAM */
        fingerprintRegister(cfg->fingerprint);

        changeState(STATE_AUTH);
    }
    else
    {
        changeState(STATE_SETUP);
    }
}