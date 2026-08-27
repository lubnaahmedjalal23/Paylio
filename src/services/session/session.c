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
    char response[512];

    /*
     * Generate a fresh session token for every authentication.
     */
    generateSessionToken(sessionToken);

    printf("\nCreating Secure Session...\n");

    createdTime = time(NULL);

    lastActivity = createdTime;

    active = 1;

    /*
     * Create the session on Paylio Cloud.
     */
    networkConnect();

    if(networkStartSession(
        sessionToken,
        getConfig()->upi,
        getConfig()->deviceToken,
        response
    ))
    {
        printf("%s\n", response);
    }
    else
    {
        printf("Unable to create cloud session.\n");

        /*
         * Cloud session creation failed.
         * Do not leave the local session active.
         */
        active = 0;

        memset(sessionToken, 0, sizeof(sessionToken));

        createdTime = 0;
        lastActivity = 0;
    }

    networkDisconnect();
}


void sessionEnd(void)
{
    char response[256];

    /*
     * Do NOT erase the token before notifying Cloud.
     */
    if(active && strlen(sessionToken) > 0)
    {
        networkConnect();

        if(networkEndSession(
            sessionToken,
            response
        ))
        {
            printf("%s\n", response);
        }
        else
        {
            printf("Unable to end cloud session.\n");
        }

        networkDisconnect();
    }

    /*
     * Only clear the local token AFTER Cloud
     * has received the session-ending request.
     */
    memset(sessionToken, 0, sizeof(sessionToken));

    active = 0;

    createdTime = 0;

    lastActivity = 0;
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
    if(!active)
        return;

    /*
     * Update local activity time.
     */
    lastActivity = time(NULL);

    /*
     * Inform Paylio Cloud.
     */
    char response[256];

    networkConnect();

    if(networkRefreshSession(
        sessionToken,
        response
    ))
    {
        printf("%s\n", response);
    }
    else
    {
        printf("Unable to refresh cloud session.\n");
    }

    networkDisconnect();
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