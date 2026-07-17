#include <stdio.h>
#include <string.h>

#include "setup.h"
#include "config.h"
#include "language.h"
#include "state.h"
#include "security.h"
#include "input.h"
#include "fingerprint.h"
#include "cloud_service.h"
#include "payment_engine.h"

void setupWizard(void)
{
    char buffer[64];
    char fingerprint[32];
    char response[512];
    char token[32];

    printf("\n=============================\n");
    printf("        PAYLIO SETUP\n");
    printf("=============================\n");

    /* Language */
    languageMenu();

    /* Name */
    do
    {
        printf("\nEnter Your Name: ");

        fgets(buffer, sizeof(buffer), stdin);

        buffer[strcspn(buffer, "\n")] = '\0';

        if(strlen(buffer) == 0)
            printf("Name cannot be empty.\n");

    } while(strlen(buffer) == 0);

    configSetUsername(buffer);

    /* UPI */
    do
    {
        printf("Enter UPI ID: ");

        fgets(buffer, sizeof(buffer), stdin);

        buffer[strcspn(buffer, "\n")] = '\0';

        if(!validateUPI(buffer))
            printf("Invalid UPI ID.\n");

    } while(!validateUPI(buffer));

    configSetUPI(buffer);

    /* Fingerprint */
    do
    {
        printf("\nRegister Fingerprint ID: ");

        fgets(fingerprint, sizeof(fingerprint), stdin);

        fingerprint[strcspn(fingerprint, "\n")] = '\0';

        if(strlen(fingerprint) == 0)
            printf("Fingerprint cannot be empty.\n");

    } while(strlen(fingerprint) == 0);

    fingerprintRegister(fingerprint);

    configSetFingerprint(fingerprint);

    /* Provider */

    printf("\nChoose Payment Provider\n");
    printf("1. PhonePe\n");
    printf("2. Google Pay\n");
    printf("3. BHIM\n");

    int choice = inputGetSelection(1, 3);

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
            configSetProvider("PHONEPE");
            break;
    }

    /* Device Token */

    if(strlen(getConfig()->deviceToken) == 0)
    {
        generateDeviceToken(token);

        configSetDeviceToken(token);

        printf("\nGenerated Device Token:\n%s\n",
               getConfig()->deviceToken);
    }
    else
    {
        strcpy(token, getConfig()->deviceToken);

        printf("\nExisting Device Token:\n%s\n",
               token);
    }

    printf("\nConnecting to Paylio Cloud...\n");

    if(cloudRegisterUser(

        getConfig()->username,

        getConfig()->upi,

        getConfig()->fingerprint,

        getConfig()->language,

        getConfig()->provider,

        getConfig()->deviceToken,

        getConfig()->deviceSecret,

        response))
    {
        if(strstr(response, "SUCCESS"))
        {
            printf("\nRegistration Successful.\n");
        }
        else if(strstr(response, "UPI_ALREADY_EXISTS"))
        {
            printf("\nExisting account found.\n");
            printf("Continuing with existing account...\n");
        }
        else if(strstr(response, "FINGERPRINT_ALREADY_EXISTS"))
        {
            printf("\nFingerprint already enrolled.\n");
            printf("Please register with another fingerprint.\n");
            return;
        }
        else if(strstr(response, "DEVICE_ALREADY_EXISTS"))
        {
            printf("\nThis Paylio device is already registered.\n");
            printf("Please contact support or reset the device.\n");
            return;
        }
        else
        {
            printf("\nRegistration Failed.\n");
            printf("%s\n", response);
            return;
        }

        /* Registration completed */

        configSetInitialized(1);

        configSave();

        printf("\nSetup Complete!\n");

        changeState(STATE_AUTH);
    }
    else
    {
        printf("\nUnable to contact Paylio Cloud.\n");
    }
}