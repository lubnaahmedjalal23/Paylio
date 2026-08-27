#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "security.h"
#include "config.h"


/* =========================================================
   RANDOM BYTES
   ========================================================= */

static int secureRandomBytes(
    unsigned char *buffer,
    size_t length)
{
    int fd;

    fd = open("/dev/urandom", O_RDONLY);

    if(fd < 0)
        return 0;

    size_t total = 0;

    while(total < length)
    {
        ssize_t n = read(
            fd,
            buffer + total,
            length - total
        );

        if(n <= 0)
        {
            close(fd);
            return 0;
        }

        total += (size_t)n;
    }

    close(fd);

    return 1;
}


/* =========================================================
   DEVICE TOKEN
   ========================================================= */

void generateDeviceToken(char token[])
{
    unsigned char randomBytes[4];

    if(!secureRandomBytes(randomBytes, sizeof(randomBytes)))
    {
        /*
         * Fallback only if /dev/urandom is unavailable.
         */
        snprintf(
            token,
            32,
            "PAYLIO-%08X",
            (unsigned)rand()
        );

        return;
    }

    unsigned int value =
        ((unsigned int)randomBytes[0] << 24) |
        ((unsigned int)randomBytes[1] << 16) |
        ((unsigned int)randomBytes[2] << 8) |
        ((unsigned int)randomBytes[3]);

    snprintf(
        token,
        32,
        "PAYLIO-%08X",
        value
    );
}


/* =========================================================
   SESSION TOKEN
   ========================================================= */

void generateSessionToken(char token[])
{
    unsigned char randomBytes[8];

    if(!secureRandomBytes(randomBytes, sizeof(randomBytes)))
    {
        snprintf(
            token,
            32,
            "SESSION-%08X",
            (unsigned)rand()
        );

        return;
    }

    unsigned long long value = 0;

    for(int i = 0; i < 8; i++)
    {
        value =
            (value << 8) |
            randomBytes[i];
    }

    snprintf(
        token,
        32,
        "SESSION-%016llX",
        value
    );
}


/* =========================================================
   FINGERPRINT VERIFICATION
   ========================================================= */

int verifyFingerprint(const char *input)
{
    const Config *cfg = getConfig();

    if(input == NULL)
        return 0;

    if(cfg == NULL)
        return 0;

    return strcmp(
        input,
        cfg->fingerprint
    ) == 0;
}
