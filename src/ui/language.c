#include <stdio.h>
#include <string.h>

#include "language.h"
#include "input.h"
#include "config.h"
#include "voice.h"
#include "haptic.h"


void languageMenu(void)
{
    int choice;
    int confirm;

    while(1)
    {
        printf("\n================================\n");
        printf("        SELECT LANGUAGE\n");
        printf("================================\n");

        printf("1. English\n");
        printf("2. Hindi\n");
        printf("3. Urdu\n");
        printf("4. Telugu\n");

        voiceSpeak(VOICE_SELECT_LANGUAGE);

        choice = inputGetSelection(1, 4);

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

            default:
                continue;
        }

        /* One readback only */

        switch(choice)
        {
            case 1:
                voiceSpeakText("English selected.");
                break;

            case 2:
                voiceSpeakText("Hindi selected.");
                break;

            case 3:
                voiceSpeakText("Urdu selected.");
                break;

            case 4:
                voiceSpeakText("Telugu selected.");
                break;
        }

        voiceSpeak(VOICE_CONFIRM_LANGUAGE);

        printf("\n1. Confirm\n");
        printf("2. Select Another Language\n");

        confirm = inputGetSelection(1, 2);

        if(confirm == 1)
        {
            configSave();

            voiceSpeakText(
                "Language confirmed and saved."
            );

            printf("\nLanguage confirmed and saved.\n");

            return;
        }

        voiceSpeakText(
            "Please select another language."
        );
    }
}