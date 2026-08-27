#include <stdio.h>
#include <stdlib.h>
#include "voice.h"

static void speakTextInternal(const char *text)
{
    char command[1024];

    snprintf(
        command,
        sizeof(command),
        "/home/lubna/Projects/Paylio/.venv/bin/python "
        "/home/lubna/Projects/Paylio/scripts/voice_bridge.py "
        "\"%s\"",
        text
    );

    system(command);
}

void voiceSpeakHI(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_WELCOME:
            speakTextInternal("Paylio mein aapka swagat hai.");
            break;

        case VOICE_SETUP:
            speakTextInternal("Paylio setup shuru ho raha hai.");
            break;

        case VOICE_SETUP_COMPLETE:
            speakTextInternal("Setup safaltapurvak poora hua.");
            break;

        case VOICE_SELECT_LANGUAGE:
            speakTextInternal(
                "Kripya apni bhasha chunein. "
                "Vikalp ek, English. "
                "Vikalp do, Hindi. "
                "Vikalp teen, Urdu. "
                "Vikalp chaar, Telugu."
            );
            break;

        case VOICE_LANGUAGE_SELECTED:
            speakTextInternal("Bhasha chun li gayi hai.");
            break;

        case VOICE_CONFIRM_LANGUAGE:
            speakTextInternal("Kripya chuni hui bhasha ki pushti karein.");
            break;

        case VOICE_ENTER_NAME:
            speakTextInternal("Kripya Braille keypad se apna naam darj karein.");
            break;

        case VOICE_NAME_READBACK:
            speakTextInternal("Aapka darj kiya gaya naam hai.");
            break;

        case VOICE_CONFIRM_NAME:
            speakTextInternal(
                "Kripya apne naam ki pushti karein. Haan ke liye yes aur dobara darj karne ke liye no chunein."
            );
            break;

        case VOICE_REENTER_NAME:
            speakTextInternal("Kripya apna naam dobara darj karein.");
            break;

        case VOICE_ENTER_UPI:
            speakTextInternal(
                "Kripya apni UPI ID darj karein. Naam aur provider ke beech at symbol ka prayog karein."
            );
            break;

        case VOICE_UPI_READBACK:
            speakTextInternal("Aapki darj ki gayi UPI ID hai.");
            break;

        case VOICE_CONFIRM_UPI:
            speakTextInternal("Kripya apni UPI ID ki pushti karein.");
            break;

        case VOICE_REENTER_UPI:
            speakTextInternal("Kripya apni UPI ID dobara darj karein.");
            break;

        case VOICE_SELECT_PROVIDER:
            speakTextInternal(
                "Payment provider chunein. "
                "Vikalp ek, PhonePe. "
                "Vikalp do, Google Pay. "
                "Vikalp teen, BHIM."
            );
            break;

        case VOICE_PROVIDER_SELECTED:
            speakTextInternal("Payment provider chun liya gaya hai.");
            break;

        case VOICE_CONFIRM_PROVIDER:
            speakTextInternal("Kripya payment provider ki pushti karein.");
            break;

        case VOICE_REGISTER_FINGER:
            speakTextInternal(
                "Kripya ek unique fingerprint identifier darj karein."
            );
            break;

        case VOICE_FINGERPRINT_REGISTERED:
            speakTextInternal("Fingerprint identifier safaltapurvak register hua.");
            break;

        case VOICE_PLACE_FINGER:
            speakTextInternal("Kripya sensor par apni ungli rakhein.");
            break;

        case VOICE_AUTH_SUCCESS:
            speakTextInternal("Authentication safal raha.");
            break;

        case VOICE_AUTH_FAILED:
            speakTextInternal("Fingerprint pahchana nahi gaya.");
            break;

        case VOICE_SESSION_EXPIRED:
            speakTextInternal(
                "Aapka secure session samapt ho gaya hai. Kripya dobara authenticate karein."
            );
            break;

        case VOICE_DEVICE_LOCKED:
            speakTextInternal("Device lock hai.");
            break;

        case VOICE_HOME:
            speakTextInternal("Home menu.");
            break;

        case VOICE_HOME_OPTIONS:
            speakTextInternal(
                "Home menu ke vikalp. "
                "Ek, Make Payment. "
                "Do, Profile. "
                "Teen, Settings. "
                "Chaar, Transaction History. "
                "Paanch, Shutdown."
            );
            break;

        case VOICE_PAYMENT:
            speakTextInternal("Payment chuna gaya hai.");
            break;

        case VOICE_ENTER_MERCHANT:
            speakTextInternal("Kripya merchant UPI ID darj karein.");
            break;

        case VOICE_MERCHANT_READBACK:
            speakTextInternal("Darj ki gayi merchant UPI ID hai.");
            break;

        case VOICE_CONFIRM_MERCHANT:
            speakTextInternal("Kripya merchant UPI ID ki pushti karein.");
            break;

        case VOICE_REENTER_MERCHANT:
            speakTextInternal("Kripya merchant UPI ID dobara darj karein.");
            break;

        case VOICE_ENTER_AMOUNT:
            speakTextInternal("Kripya payment amount darj karein.");
            break;

        case VOICE_AMOUNT_READBACK:
            speakTextInternal("Darj ki gayi payment amount hai.");
            break;

        case VOICE_CONFIRM_AMOUNT:
            speakTextInternal("Kripya payment amount ki pushti karein.");
            break;

        case VOICE_REENTER_AMOUNT:
            speakTextInternal("Kripya payment amount dobara darj karein.");
            break;

        case VOICE_CONFIRM_PAYMENT:
            speakTextInternal("Kripya payment ki pushti karein.");
            break;

        case VOICE_PAYMENT_SUMMARY:
            speakTextInternal("Payment summary.");
            break;

        case VOICE_PROCESSING:
            speakTextInternal("Payment surakshit roop se process ho raha hai.");
            break;

        case VOICE_PAYMENT_APPROVED:
            speakTextInternal("Payment approve ho gaya hai.");
            break;

        case VOICE_PAYMENT_SUCCESS:
            speakTextInternal("Payment safal raha.");
            break;

        case VOICE_PAYMENT_FAILED:
            speakTextInternal("Payment asafal raha.");
            break;

        case VOICE_PAYMENT_CANCELLED:
            speakTextInternal("Payment cancel kar diya gaya hai.");
            break;

        case VOICE_PROFILE:
            speakTextInternal("Profile chuna gaya hai.");
            break;

        case VOICE_SETTINGS:
            speakTextInternal("Settings chuna gaya hai.");
            break;

        case VOICE_HISTORY:
            speakTextInternal("Transaction history chuni gayi hai.");
            break;

        case VOICE_LANGUAGE_OPTIONS:
            speakTextInternal(
                "Language settings. "
                "Ek, English. Do, Hindi. Teen, Urdu. Chaar, Telugu."
            );
            break;

        case VOICE_VOICE_OPTIONS:
            speakTextInternal("Voice settings.");
            break;

        case VOICE_VOLUME_OPTIONS:
            speakTextInternal("Volume settings. Kripya volume level chunein.");
            break;

        case VOICE_HISTORY_OPTIONS:
            speakTextInternal("Transaction history options.");
            break;

        case VOICE_INVALID_INPUT:
            speakTextInternal("Galat input. Kripya dobara koshish karein.");
            break;

        case VOICE_INVALID_UPI:
            speakTextInternal("Galat UPI ID. Kripya dobara jaanch karein.");
            break;

        case VOICE_INVALID_AMOUNT:
            speakTextInternal("Galat payment amount.");
            break;

        case VOICE_INVALID_NAME:
            speakTextInternal("Galat naam. Sirf English letters ka prayog karein.");
            break;

        case VOICE_INVALID_FINGERPRINT:
            speakTextInternal("Galat fingerprint identifier.");
            break;

        case VOICE_CONFIRM:
            speakTextInternal("Kripya pushti karein.");
            break;

        case VOICE_REENTER:
            speakTextInternal("Kripya information dobara darj karein.");
            break;

        case VOICE_GO_BACK:
            speakTextInternal("Pichhle menu par wapas ja rahe hain.");
            break;

        case VOICE_SECURITY_CHECK:
            speakTextInternal("Security verification ki ja rahi hai.");
            break;

        case VOICE_SESSION_VALID:
            speakTextInternal("Secure session valid hai.");
            break;

        case VOICE_DEVICE_TRUSTED:
            speakTextInternal("Device trust verification safal raha.");
            break;

        case VOICE_NONCE_GENERATED:
            speakTextInternal("Fresh security nonce generate hua.");
            break;

        case VOICE_HMAC_VERIFIED:
            speakTextInternal("HMAC signature successfully verify hua.");
            break;

        case VOICE_REPLAY_CHECK_PASSED:
            speakTextInternal("Replay protection check pass hua.");
            break;

        case VOICE_GOODBYE:
            speakTextInternal("Alvida. Paylio securely shutdown ho raha hai.");
            break;

        default:
            break;
    }
}

void voiceSpeakTextHI(const char *text)
{
    if(text != NULL)
        speakTextInternal(text);
}

void voiceSpeakCharHI(char character)
{
    char text[128];

    if(character == '@')
        snprintf(text, sizeof(text), "at");
    else if(character == '.')
        snprintf(text, sizeof(text), "dot");
    else if(character == ' ')
        snprintf(text, sizeof(text), "space");
    else
        snprintf(text, sizeof(text), "Character %c", character);

    speakTextInternal(text);
}

void voiceSpeakNumberHI(double number)
{
    char text[128];

    snprintf(
        text,
        sizeof(text),
        "Number %.2f",
        number
    );

    speakTextInternal(text);
}