#include <stdio.h>
#include "logger.h"
#include "boot.h"
#include "state.h"
#include "config.h"

int main(void)
{
    loggerInit();

    logMessage("Paylio Boot Started");

    if(!configInit())
{
    return 1;
}

const Config *cfg = getConfig();

printf("\n");
printf("User : %s\n", cfg->username);
printf("UPI  : %s\n", cfg->upi);
printf("Lang : %s\n\n", cfg->language);

    bootSystem();

    runStateMachine();

    logMessage("System Shutdown");

    return 0;
}