#include "logger.h"
#include "config.h"
#include "boot.h"
#include "state.h"

int main(void)
{
    loggerInit();

    logMessage("Paylio Boot Started");

    if (!configInit())
    {
        return 1;
    }

    bootSystem();

    while (getState() != STATE_SHUTDOWN)
    {
        runCurrentState();
    }

    logMessage("System Shutdown");

    return 0;
}