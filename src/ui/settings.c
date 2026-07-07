#include <stdio.h>

#include "settings.h"
#include "state.h"
#include "config.h"

void settingsMenu(void)
{
    int choice;

    printf("\n===========================\n");
    printf("        SETTINGS\n");
    printf("===========================\n");

    printf("1. Language\n");
    printf("2. Voice\n");
    printf("3. Volume\n");
    printf("4. Factory Reset\n");
    printf("5. Back\n");

    printf("\nChoice: ");
    scanf("%d", &choice);
    getchar();

    switch(choice)
    {
        case 1:
            printf("Language settings coming soon.\n");
            break;

        case 2:
            printf("Voice settings coming soon.\n");
            break;

        case 3:
            printf("Volume settings coming soon.\n");
            break;

        case 4:
            printf("Factory Reset coming soon.\n");
            break;

        default:
            break;
    }

    changeState(STATE_HOME);
}