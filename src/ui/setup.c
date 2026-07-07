#include <stdio.h>
#include <string.h>
#include "setup.h"
#include "config.h"
#include "language.h"
#include "state.h"

void setupWizard(void)
{
    char buffer[64];

    printf("\n=============================\n");
    printf("      PAYLIO SETUP\n");
    printf("=============================\n");

    languageMenu();

    printf("\nEnter Your Name: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    configSetUsername(buffer);

    printf("Enter UPI ID: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    configSetUPI(buffer);

    printf("\nChoose Payment Provider\n");
    printf("1. PhonePe\n");
    printf("2. Google Pay\n");
    printf("3. BHIM\n");

    int choice;
    scanf("%d", &choice);
    getchar();

    switch(choice)
    {
        case 1:
            configSetProvider("PHONEPE");
            break;

        case 2:
            configSetProvider("GPAY");
            break;

        case 3:
            configSetProvider("BHIM");
            break;

        default:
            configSetProvider("UNKNOWN");
    }

    printf("Register Fingerprint (type anything): ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    configSetFingerprint(buffer);

    configSetInitialized(1);

    configSave();

    changeState(STATE_AUTH);

    printf("\nSetup Complete!\n");
}