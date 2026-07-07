#include <stdio.h>

#include "profile.h"
#include "config.h"
#include "state.h"

void profileMenu(void)
{
    const Config *cfg = getConfig();

    printf("\n====== PROFILE ======\n");

    printf("User      : %s\n",cfg->username);
    printf("UPI       : %s\n",cfg->upi);
    printf("Provider  : %s\n",cfg->provider);
    printf("Language  : %s\n",cfg->language);

    printf("\nPress ENTER...");
    getchar();

    changeState(STATE_HOME);
}