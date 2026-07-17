#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <openssl/hmac.h>
#include <openssl/evp.h>

#include "crypto.h"

void generateDeviceSecret(char *secret)
{
    static int seeded = 0;

    const char charset[] = "0123456789ABCDEF";

    if(!seeded)
    {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    for(int i = 0; i < 64; i++)
    {
        secret[i] = charset[rand() % 16];
    }

    secret[64] = '\0';
}

int cryptoGenerateHMAC(
    const unsigned char *data,
    size_t dataLength,
    const char *secret,
    char *outputHex)
{
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digestLength = 0;

    HMAC(
        EVP_sha256(),
        secret,
        (int)strlen(secret),
        data,
        dataLength,
        digest,
        &digestLength
    );

    for(unsigned int i = 0; i < digestLength; i++)
    {
        sprintf(outputHex + (i * 2), "%02X", digest[i]);
    }

    outputHex[digestLength * 2] = '\0';

    return 1;
}