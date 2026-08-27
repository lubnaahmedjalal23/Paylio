#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "settings.h"
#include "state.h"
#include "config.h"
#include "voice.h"
#include "input.h"


/*--------------------------------------------------*/
/* Save Settings                                    */
/*--------------------------------------------------*/

static void saveSettings(void)
{
    if(!configSave())
    {
        printf("\nFailed to save settings.\n");

        voiceSpeakText(
            "Failed to save settings."
        );
    }
    else
    {
        printf("\nSettings saved successfully.\n");

        voiceSpeakText(
            "Settings saved successfully."
        );
    }
}


/*--------------------------------------------------*/
/* Language Settings                                */
/*--------------------------------------------------*/

static void languageSettings(void)
{
    int choice;

    printf("\n===========================\n");
    printf("          LANGUAGE\n");
    printf("===========================\n");

    printf("1. English\n");
    printf("2. Hindi\n");
    printf("3. Urdu\n");
    printf("4. Telugu\n");
    printf("0. Back\n");

    voiceSpeak(
        VOICE_LANGUAGE_OPTIONS
    );

    voiceSpeakText(
        "Press 1 for English. "
        "Press 2 for Hindi. "
        "Press 3 for Urdu. "
        "Press 4 for Telugu. "
        "Press 0 to go back."
    );

    choice = inputGetSelection(0, 4);

    switch(choice)
    {
        case 1:

            configSetLanguage("EN");

            printf(
                "\nLanguage changed to English.\n"
            );

            voiceSpeakText(
                "Language changed to English."
            );

            saveSettings();

            break;


        case 2:

            configSetLanguage("HI");

            printf(
                "\nLanguage changed to Hindi.\n"
            );

            voiceSpeakText(
                "Language changed to Hindi."
            );

            saveSettings();

            break;


        case 3:

            configSetLanguage("UR");

            printf(
                "\nLanguage changed to Urdu.\n"
            );

            voiceSpeakText(
                "Language changed to Urdu."
            );

            saveSettings();

            break;


        case 4:

            configSetLanguage("TE");

            printf(
                "\nLanguage changed to Telugu.\n"
            );

            voiceSpeakText(
                "Language changed to Telugu."
            );

            saveSettings();

            break;


        case 0:

            voiceSpeak(
                VOICE_GO_BACK
            );

            break;
    }
}


/*--------------------------------------------------*/
/* Voice Settings                                   */
/*--------------------------------------------------*/

static void voiceSettings(void)
{
    int choice;

    printf("\n===========================\n");
    printf("           VOICE\n");
    printf("===========================\n");

    printf(
        "Current Voice : %s\n",
        getConfig()->voice
    );

    printf("\n1. Voice ON\n");
    printf("2. Voice OFF\n");
    printf("0. Back\n");

    /*
     * Announce the current voice state before
     * presenting the choices.
     */
    if(strcmp(
        getConfig()->voice,
        "ON"
    ) == 0)
    {
        voiceSpeakText(
            "Voice settings. "
            "Voice is currently on."
        );
    }
    else
    {
        voiceSpeakText(
            "Voice settings. "
            "Voice is currently off."
        );
    }

    voiceSpeakText(
        "Press 1 to turn voice on. "
        "Press 2 to turn voice off. "
        "Press 0 to go back."
    );

    choice = inputGetSelection(0, 2);

    switch(choice)
    {
        case 1:

            strncpy(
                ((Config *)getConfig())->voice,
                "ON",
                sizeof(getConfig()->voice) - 1
            );

            ((Config *)getConfig())->voice[
                sizeof(getConfig()->voice) - 1
            ] = '\0';

            printf(
                "\nVoice enabled.\n"
            );

            voiceSpeakText(
                "Voice enabled."
            );

            saveSettings();

            break;


        case 2:

            strncpy(
                ((Config *)getConfig())->voice,
                "OFF",
                sizeof(getConfig()->voice) - 1
            );

            ((Config *)getConfig())->voice[
                sizeof(getConfig()->voice) - 1
            ] = '\0';

            printf(
                "\nVoice disabled.\n"
            );

            /*
             * This is the final voice message before
             * disabling voice.
             */
            voiceSpeakText(
                "Voice will now be disabled."
            );

            saveSettings();

            break;


        case 0:

            voiceSpeak(
                VOICE_GO_BACK
            );

            break;
    }
}


/*--------------------------------------------------*/
/* Volume Settings                                  */
/*--------------------------------------------------*/

static void volumeSettings(void)
{
    char buffer[32];
    char *endptr;

    long volume;


    printf("\n===========================\n");
    printf("          VOLUME\n");
    printf("===========================\n");

    printf(
        "Current Volume : %d\n",
        getConfig()->volume
    );

    printf("\nVolume levels: 0 to 10\n");
    printf("0 is silent.\n");

    voiceSpeakText(
        "Volume settings."
    );

    voiceSpeakText(
        "Current volume is."
    );

    voiceSpeakNumber(
        getConfig()->volume
    );

    voiceSpeakText(
        "Enter a volume level from 0 to 10. "
        "Press 0 to set volume to silent."
    );


    /*
     * Read as a string instead of scanf().
     *
     * This prevents invalid input from breaking
     * the menu and also fixes the previous
     * strtol implicit declaration warning.
     */
    while(1)
    {
        if(!inputGetString(
            "\nVolume (0-10): ",
            buffer,
            sizeof(buffer),
            0))
        {
            return;
        }

        volume = strtol(
            buffer,
            &endptr,
            10
        );

        /*
         * Entire input must be numeric.
         */
        if(*endptr != '\0')
        {
            printf(
                "\nInvalid volume. Enter a number from 0 to 10.\n"
            );

            voiceSpeakText(
                "Invalid volume. "
                "Please enter a number from 0 to 10."
            );

            continue;
        }

        if(volume < 0 || volume > 10)
        {
            printf(
                "\nInvalid volume. Enter a number from 0 to 10.\n"
            );

            voiceSpeakText(
                "Invalid volume. "
                "Please enter a number from 0 to 10."
            );

            continue;
        }

        break;
    }


    ((Config *)getConfig())->volume = (int)volume;

    printf(
        "\nVolume changed to %d.\n",
        (int)volume
    );

    voiceSpeakText(
        "Volume changed to."
    );

    voiceSpeakNumber(
        volume
    );

    saveSettings();
}


/*--------------------------------------------------*/
/* Factory Reset                                    */
/*--------------------------------------------------*/

static void factoryReset(void)
{
    /*
     * Factory reset intentionally disabled for now.
     *
     * We do not want accidental configuration
     * deletion while the Paylio accessibility
     * workflow is being finalized.
     */
    printf(
        "\nFactory Reset is currently disabled.\n"
    );

    voiceSpeakText(
        "Factory reset is currently disabled."
    );
}


/*--------------------------------------------------*/
/* Settings Menu                                    */
/*--------------------------------------------------*/

void settingsMenu(void)
{
    int choice;

    printf("\n===========================\n");
    printf("          SETTINGS\n");
    printf("===========================\n");

    printf("1. Language\n");
    printf("2. Voice\n");
    printf("3. Volume\n");
    printf("4. Factory Reset\n");
    printf("0. Back\n");

    printf(
        "\nCurrent Language : %s\n",
        getConfig()->language
    );

    printf(
        "Current Voice    : %s\n",
        getConfig()->voice
    );

    printf(
        "Current Volume   : %d\n",
        getConfig()->volume
    );


    /*
     * Voice announcement
     */
    voiceSpeak(
        VOICE_SETTINGS
    );

    voiceSpeakText(
        "Settings options. "
        "Option 1, Language. "
        "Option 2, Voice. "
        "Option 3, Volume. "
        "Option 4, Factory Reset. "
        "Press 0 to go back."
    );


    choice = inputGetSelection(0, 4);


    switch(choice)
    {
        case 1:

            languageSettings();

            /*
             * Return to Settings after the
             * language submenu.
             */
            changeState(STATE_SETTINGS);

            break;


        case 2:

            voiceSettings();

            changeState(STATE_SETTINGS);

            break;


        case 3:

            volumeSettings();

            changeState(STATE_SETTINGS);

            break;


        case 4:

            factoryReset();

            changeState(STATE_SETTINGS);

            break;


        case 0:

            voiceSpeak(
                VOICE_GO_BACK
            );

            changeState(STATE_HOME);

            break;
    }
}

