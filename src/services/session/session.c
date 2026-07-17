#include <stdio.h>
#include <string.h>
#include <time.h>

#include "session.h"
#include "security.h"
#include "network.h"
#include "config.h"

#define SESSION_TIMEOUT 120

static char sessionToken[32];

static int active = 0;

static time_t createdTime;

static time_t lastActivity;

void sessionStart(void)
{
    generateSessionToken(sessionToken);

    printf("Secure Session Created.\n");

    createdTime = time(NULL);

    lastActivity = createdTime;

    active = 1;

    char response[512];

    networkStartSession(
        sessionToken,
        getConfig()->upi,
        getConfig()->deviceToken,
        response
);

    printf("%s\n", response);

}

void sessionEnd(void)
{
   memset(sessionToken, 0, sizeof(sessionToken));

   char response[256];

    networkEndSession(
        sessionToken,
        response
);

    active = 0;

    createdTime = 0;

    lastActivity = 0;

    active = 0;
}

const char *sessionGetToken(void)
{
    return sessionToken;
}

int sessionIsActive(void)
{
    if(!active)
        return 0;

    if(sessionExpired())
    {
        sessionEnd();

        return 0;
    }

    return 1;
}

void sessionRefresh(void)
{
    if(active)
        lastActivity = time(NULL);
    char response[256];

    networkRefreshSession(
        sessionToken,
        response
);
}

int sessionExpired(void)
{
    if(!active)
        return 1;

    time_t now = time(NULL);

    return (now - lastActivity) >= SESSION_TIMEOUT;
}

int sessionTimeRemaining(void)
{
    if(!active)
        return 0;

    time_t now = time(NULL);

    int remaining =
        SESSION_TIMEOUT - (now - lastActivity);

    if(remaining < 0)
        remaining = 0;

    return remaining;
}