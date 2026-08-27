#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "setup.h"
#include "config.h"
#include "language.h"
#include "state.h"
#include "security.h"
#include "input.h"
#include "fingerprint.h"
#include "cloud_service.h"
#include "payment_engine.h"
#include "voice.h"
#include "haptic.h"

/*--------------------------------------------------*/
/* Character Readback                               */
/*--------------------------------------------------*/

static void speakCharacters(const char *text)
{
    size_t i;

    if(text == NULL)
        return;

    for(i = 0; text[i] != '\0'; i++)
    {
        voiceSpeakChar(text[i]);
    }
}


/*--------------------------------------------------*/
/* Confirm Name                                     */
/*--------------------------------------------------*/

static int confirmName(const char *name)
{
    int choice;

    printf(
        "\nName : %s\n",
        name
    );

    voiceSpeakText(
        "Your entered name is."
    );

    speakCharacters(name);

    voiceSpeakText(
        "Complete name."
    );

    voiceSpeakText(name);

    voiceSpeakText(
        "Press 1 to confirm your name. "
        "Press 2 to enter your name again."
    );

    printf("\n1. Confirm Name\n");
    printf("2. Enter Name Again\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Confirm UPI                                     */
/*--------------------------------------------------*/

static int confirmUPI(const char *upi)
{
    int choice;

    printf(
        "\nUPI ID : %s\n",
        upi
    );

    voiceSpeakText(
        "Your entered UPI ID is."
    );

    speakCharacters(upi);

    voiceSpeakText(
        "Complete UPI ID."
    );

    voiceSpeakText(upi);

    voiceSpeakText(
        "Press 1 to confirm your UPI ID. "
        "Press 2 to enter your UPI ID again."
    );

    printf("\n1. Confirm UPI\n");
    printf("2. Enter UPI Again\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Confirm Provider                                */
/*--------------------------------------------------*/

static int confirmProvider(const char *provider)
{
    int choice;

    printf(
        "\nProvider : %s\n",
        provider
    );

    voiceSpeakText(
        "Payment provider selected."
    );

    voiceSpeakText(provider);

    voiceSpeakText(
        "Press 1 to confirm this provider. "
        "Press 2 to select another provider."
    );

    printf("\n1. Confirm Provider\n");
    printf("2. Select Another Provider\n");

    choice = inputGetSelection(1, 2);

    return choice == 1;
}


/*--------------------------------------------------*/
/* Provider Selection                              */
/*--------------------------------------------------*/

static void selectProvider(void)
{
    while(1)
    {
        int choice;

        printf("\n");
        printf("===========================\n");
        printf("    PAYMENT PROVIDER\n");
        printf("===========================\n");

        printf("1. PhonePe\n");
        printf("2. Google Pay\n");
        printf("3. BHIM\n");

        voiceSpeakText(
            "Please select your payment provider. "
            "Option 1, PhonePe. "
            "Option 2, Google Pay. "
            "Option 3, BHIM."
        );

        choice = inputGetSelection(1, 3);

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
        }

        if(confirmProvider(
            getConfig()->provider
        ))
        {
            return;
        }

        voiceSpeakText(
            "Please select another payment provider."
        );
    }
}


/*--------------------------------------------------*/
/* Setup Wizard                                    */
/*--------------------------------------------------*/

void setupWizard(void)
{
    char buffer[64];
    char fingerprint[32];
    char response[512];
    char token[32];


    printf("\n");
    printf("=============================\n");
    printf("        PAYLIO SETUP\n");
    printf("=============================\n");

    voiceSpeak(
        VOICE_SETUP
    );


    /*--------------------------------------------------*/
    /* Language                                       */
    /*--------------------------------------------------*/

    languageMenu();


    /*--------------------------------------------------*/
    /* Name                                            */
    /*--------------------------------------------------*/

    while(1)
    {
        voiceSpeak(
            VOICE_ENTER_NAME
        );

        if(!inputGetString(
            "\nEnter Your Name: ",
            buffer,
            sizeof(buffer),
            0))
        {
            return;
        }

        if(confirmName(buffer))
        {
            configSetUsername(buffer);
            break;
        }

        voiceSpeak(
            VOICE_REENTER_NAME
        );
    }


    /*--------------------------------------------------*/
    /* UPI                                             */
    /*--------------------------------------------------*/

    while(1)
    {
        voiceSpeak(
            VOICE_ENTER_UPI
        );

        if(!inputGetString(
            "\nEnter UPI ID: ",
            buffer,
            sizeof(buffer),
            0))
        {
            return;
        }

        if(!validateUPI(buffer))
        {
            voiceSpeak(
                VOICE_INVALID_UPI
            );

            hapticPlay(HAPTIC_ERROR);

            continue;
        }

        if(confirmUPI(buffer))
        {
            configSetUPI(buffer);
            break;
        }

        voiceSpeak(
            VOICE_REENTER_UPI
        );
    }


    /*--------------------------------------------------*/
    /* Fingerprint                                    */
    /*--------------------------------------------------*/

    voiceSpeak(
        VOICE_REGISTER_FINGER
    );

    while(1)
    {
        printf(
            "\nRegister Fingerprint ID: "
        );

        if(!inputGetString(
            "",
            fingerprint,
            sizeof(fingerprint),
            0))
        {
            return;
        }

        if(strlen(fingerprint) == 0)
        {
            voiceSpeak(
                VOICE_INVALID_FINGERPRINT
            );

            continue;
        }

        break;
    }

    fingerprintRegister(
        fingerprint
    );

    configSetFingerprint(
        fingerprint
    );

    voiceSpeak(
        VOICE_FINGERPRINT_REGISTERED
    );


    /*--------------------------------------------------*/
    /* Provider                                       */
    /*--------------------------------------------------*/

    selectProvider();


    /*--------------------------------------------------*/
    /* Device Token                                   */
    /*--------------------------------------------------*/

    if(strlen(
        getConfig()->deviceToken
    ) == 0)
    {
        generateDeviceToken(token);

        configSetDeviceToken(token);

        printf(
            "\nGenerated Device Token:\n%s\n",
            getConfig()->deviceToken
        );
    }
    else
    {
        strcpy(
            token,
            getConfig()->deviceToken
        );

        printf(
            "\nExisting Device Token:\n%s\n",
            token
        );
    }


    /*--------------------------------------------------*/
    /* Cloud Registration                              */
    /*--------------------------------------------------*/

    printf(
        "\nConnecting to Paylio Cloud...\n"
    );

    voiceSpeakText(
        "Connecting to Paylio Cloud."
    );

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
        if(strstr(
            response,
            "SUCCESS"
        ))
        {
            printf(
                "\nRegistration Successful.\n"
            );

            voiceSpeakText(
                "Registration successful."
            );
        }
        else if(strstr(
            response,
            "UPI_ALREADY_EXISTS"
        ))
        {
            printf(
                "\nExisting account found.\n"
            );

            printf(
                "Continuing with existing account...\n"
            );

            voiceSpeakText(
                "Existing account found. "
                "Continuing with the existing account."
            );
        }
        else if(strstr(
            response,
            "FINGERPRINT_ALREADY_EXISTS"
        ))
        {
            printf(
                "\nFingerprint already enrolled.\n"
            );

            voiceSpeakText(
                "Fingerprint already enrolled. "
                "Please register another fingerprint."
            );

            return;
        }
        else if(strstr(
            response,
            "DEVICE_ALREADY_EXISTS"
        ))
        {
            printf(
                "\nThis Paylio device is already registered.\n"
            );

            voiceSpeakText(
                "This Paylio device is already registered."
            );

            return;
        }
        else
        {
            printf(
                "\nRegistration Failed.\n"
            );

            printf(
                "%s\n",
                response
            );

            voiceSpeakText(
                "Registration failed."
            );

            return;
        }


        /*--------------------------------------------------*/
        /* Save Configuration                              */
        /*--------------------------------------------------*/

        configSetInitialized(1);

        configSave();

        printf(
            "\nSetup Complete!\n"
        );

        voiceSpeak(
            VOICE_SETUP_COMPLETE
        );

        changeState(
            STATE_AUTH
        );
    }
    else
    {
        printf(
            "\nUnable to contact Paylio Cloud.\n"
        );

        voiceSpeakText(
            "Unable to contact Paylio Cloud."
        );
    }
}