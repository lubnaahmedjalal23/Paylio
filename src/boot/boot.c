#include <stdio.h>

#include "boot.h"
#include "ui.h"
#include "config.h"
#include "state.h"
#include "fingerprint.h"
#include "voice.h"


void bootSystem(void)
{
    const Config *cfg = getConfig();

    showWelcomeScreen();

    if(cfg->initialized)
    {
        printf("\nExisting Paylio device detected.\n");

        fingerprintRegister(cfg->fingerprint);

        voiceSpeak(VOICE_PLACE_FINGER);

        changeState(STATE_AUTH);
    }
    else
    {
        changeState(STATE_SETUP);
    }
}