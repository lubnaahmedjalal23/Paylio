#include <stdio.h>

#include "home.h"
#include "state.h"

void homeMenu(void)
{
    int choice;

    printf("\n========== HOME ==========\n");

    printf("1. Make Payment\n");
    printf("2. Profile\n");
    printf("3. Settings\n");
    printf("4. Transaction History\n");
    printf("5. Shutdown\n");

    printf("\nChoice : ");

    scanf("%d",&choice);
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
            printf("\nHistory coming soon...\n");
            break;

        case 5:
            changeState(STATE_SHUTDOWN);
            break;

        default:
            printf("Invalid Option\n");
    }
}