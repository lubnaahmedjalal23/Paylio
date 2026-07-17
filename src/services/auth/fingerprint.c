#include <stdio.h>
#include <string.h>
#include <time.h>

#include "fingerprint.h"

static char registeredFingerprint[MAX_FINGERPRINT] = "";

static int failedAttempts = 0;

static time_t lockUntil = 0;

void fingerprintRegister(const char *finger)
{
    strcpy(
        registeredFingerprint,
        finger
    );

    failedAttempts = 0;
}

int fingerprintIsLocked(void)
{
    if(time(NULL) < lockUntil)
        return 1;

    return 0;
}

void fingerprintResetAttempts(void)
{
    failedAttempts = 0;
}

int fingerprintVerify(const char *finger)
{
    if(fingerprintIsLocked())
    {
        int remaining =
    (int)(lockUntil - time(NULL));

        printf("\n");
        printf("============================\n");
        printf(" DEVICE LOCKED\n");
        printf("============================\n");
        printf("Retry after %d seconds\n",
            remaining);
        printf("============================\n");
        return 0;
    }

    if(strcmp(
            finger,
            registeredFingerprint
        ) == 0)
    {
        failedAttempts = 0;

        return 1;
    }

    failedAttempts++;

    printf(
        "\nFingerprint Incorrect (%d/3)\n",
        failedAttempts
    );

    if(failedAttempts >= 3)
    {
        lockUntil = time(NULL) + 30;

        printf("\nToo many failed attempts.\n");
        printf("Device locked for 30 seconds.\n");
        printf("Please try again later.\n");
    }

    return 0;
}