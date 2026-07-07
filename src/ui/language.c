#include <stdio.h>

#include "language.h"
#include "input.h"
#include "config.h"

void languageMenu(void)
{
    int choice;

    printf("\n===== Select Language =====\n");
    printf("1. English\n");
    printf("2. Hindi\n");
    printf("3. Urdu\n");
    printf("4. Telugu\n");

    choice = inputGetSelection(1,4);

    switch(choice)
    {
        case 1:
            configSetLanguage("EN");
            break;

        case 2:
            configSetLanguage("HI");
            break;

        case 3:
            configSetLanguage("UR");
            break;

        case 4:
            configSetLanguage("TE");
            break;
    }

    configSave();

    printf("Language saved.\n");
}