#include <stdio.h>

#include "home.h"
#include "state.h"
#include "session.h"

void homeMenu(void)
{
    int choice;

    /* Refresh session whenever user reaches Home */
    sessionRefresh();

    printf("\n========== HOME ==========\n");

    printf("1. Make Payment\n");
    printf("2. Profile\n");
    printf("3. Settings\n");
    printf("4. Transaction History\n");
    printf("5. Shutdown\n");

    printf("\nChoice : ");

    scanf("%d", &choice);
    getchar();

    switch(choice)
    {
        case 1:
            changeState(STATE_PAYMENT);
            break;

        case 2:
            changeState(STATE_PROFILE);
            break;

        case 3:
            changeState(STATE_SETTINGS);
            break;

        case 4:
            changeState(STATE_HISTORY);
            break;

        case 5:
            sessionEnd();
            changeState(STATE_SHUTDOWN);
            break;

        default:
            printf("Invalid Option\n");
            break;
    }
}