#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "security.h"
#include "config.h"

void generateDeviceToken(char token[])
{
    sprintf(token, "PAYLIO-%08X", (unsigned)rand());
}

void generateSessionToken(char token[])
{
    sprintf(token, "SESSION-%08X", (unsigned)rand());
}

int verifyFingerprint(const char *input)
{
    const Config *cfg = getConfig();

    return strcmp(input, cfg->fingerprint) == 0;
}