#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "security.h"
#include "config.h"

void generateDeviceToken(char token[])
{
    sprintf(token,"PAYLIO-%06d",rand()%1000000);
}

int verifyFingerprint(const char *input)
{
    const Config *cfg = getConfig();

    return strcmp(input,cfg->fingerprint)==0;
}