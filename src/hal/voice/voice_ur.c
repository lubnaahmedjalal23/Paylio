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

void voiceSpeakUR(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_WELCOME:
            speakTextInternal("Paylio mein khush aamdeed.");
            break;

        case VOICE_SETUP:
            speakTextInternal("Paylio setup shuru ho raha hai.");
            break;

        case VOICE_SETUP_COMPLETE:
            speakTextInternal("Setup kamyabi se mukammal ho gaya.");
            break;

        case VOICE_SELECT_LANGUAGE:
            speakTextInternal(
                "Meherbani karke apni zaban muntakhib karein. "
                "Option ek, English. "
                "Option do, Hindi. "
                "Option teen, Urdu. "
                "Option chaar, Telugu."
            );
            break;

        case VOICE_LANGUAGE_SELECTED:
            speakTextInternal("Zaban muntakhib kar li gayi hai.");
            break;

        case VOICE_CONFIRM_LANGUAGE:
            speakTextInternal("Meherbani karke apni zaban ki tasdeeq karein.");
            break;

        case VOICE_ENTER_NAME:
            speakTextInternal("Meherbani karke Braille keypad se apna naam darj karein.");
            break;

        case VOICE_NAME_READBACK:
            speakTextInternal("Aap ka darj kiya gaya naam hai.");
            break;

        case VOICE_CONFIRM_NAME:
            speakTextInternal("Meherbani karke apne naam ki tasdeeq karein.");
            break;

        case VOICE_REENTER_NAME:
            speakTextInternal("Meherbani karke apna naam dobara darj karein.");
            break;

        case VOICE_ENTER_UPI:
            speakTextInternal(
                "Meherbani karke apni UPI ID darj karein. Naam aur provider ke darmiyan at symbol istemal karein."
            );
            break;

        case VOICE_UPI_READBACK:
            speakTextInternal("Aap ki darj ki gayi UPI ID hai.");
            break;

        case VOICE_CONFIRM_UPI:
            speakTextInternal("Meherbani karke apni UPI ID ki tasdeeq karein.");
            break;

        case VOICE_REENTER_UPI:
            speakTextInternal("Meherbani karke apni UPI ID dobara darj karein.");
            break;

        case VOICE_SELECT_PROVIDER:
            speakTextInternal(
                "Payment provider muntakhib karein. "
                "Option ek, PhonePe. "
                "Option do, Google Pay. "
                "Option teen, BHIM."
            );
            break;

        case VOICE_PROVIDER_SELECTED:
            speakTextInternal("Payment provider muntakhib kar liya gaya hai.");
            break;

        case VOICE_CONFIRM_PROVIDER:
            speakTextInternal("Meherbani karke payment provider ki tasdeeq karein.");
            break;

        case VOICE_REGISTER_FINGER:
            speakTextInternal("Meherbani karke ek unique fingerprint identifier darj karein.");
            break;

        case VOICE_FINGERPRINT_REGISTERED:
            speakTextInternal("Fingerprint identifier kamyabi se register ho gaya.");
            break;

        case VOICE_PLACE_FINGER:
            speakTextInternal("Meherbani karke sensor par apni ungli rakhein.");
            break;

        case VOICE_AUTH_SUCCESS:
            speakTextInternal("Authentication kamyab raha.");
            break;

        case VOICE_AUTH_FAILED:
            speakTextInternal("Fingerprint ki tasdeeq nahi ho saki.");
            break;

        case VOICE_SESSION_EXPIRED:
            speakTextInternal("Aap ka secure session khatam ho gaya hai. Dobara authenticate karein.");
            break;

        case VOICE_DEVICE_LOCKED:
            speakTextInternal("Device lock hai.");
            break;

        case VOICE_HOME:
            speakTextInternal("Home menu.");
            break;

        case VOICE_HOME_OPTIONS:
            speakTextInternal(
                "Home menu ke options. "
                "Ek, Make Payment. "
                "Do, Profile. "
                "Teen, Settings. "
                "Chaar, Transaction History. "
                "Paanch, Shutdown."
            );
            break;

        case VOICE_PAYMENT:
            speakTextInternal("Payment muntakhib ki gayi hai.");
            break;

        case VOICE_ENTER_MERCHANT:
            speakTextInternal("Meherbani karke merchant UPI ID darj karein.");
            break;

        case VOICE_MERCHANT_READBACK:
            speakTextInternal("Darj ki gayi merchant UPI ID hai.");
            break;

        case VOICE_CONFIRM_MERCHANT:
            speakTextInternal("Meherbani karke merchant UPI ID ki tasdeeq karein.");
            break;

        case VOICE_REENTER_MERCHANT:
            speakTextInternal("Meherbani karke merchant UPI ID dobara darj karein.");
            break;

        case VOICE_ENTER_AMOUNT:
            speakTextInternal("Meherbani karke payment amount darj karein.");
            break;

        case VOICE_AMOUNT_READBACK:
            speakTextInternal("Darj ki gayi payment amount hai.");
            break;

        case VOICE_CONFIRM_AMOUNT:
            speakTextInternal("Meherbani karke payment amount ki tasdeeq karein.");
            break;

        case VOICE_REENTER_AMOUNT:
            speakTextInternal("Meherbani karke payment amount dobara darj karein.");
            break;

        case VOICE_CONFIRM_PAYMENT:
            speakTextInternal("Meherbani karke payment ki tasdeeq karein.");
            break;

        case VOICE_PAYMENT_SUMMARY:
            speakTextInternal("Payment summary.");
            break;

        case VOICE_PROCESSING:
            speakTextInternal("Payment mehfooz tareeqe se process ho rahi hai.");
            break;

        case VOICE_PAYMENT_APPROVED:
            speakTextInternal("Payment approve ho gayi hai.");
            break;

        case VOICE_PAYMENT_SUCCESS:
            speakTextInternal("Payment kamyab rahi.");
            break;

        case VOICE_PAYMENT_FAILED:
            speakTextInternal("Payment nakaam rahi.");
            break;

        case VOICE_PAYMENT_CANCELLED:
            speakTextInternal("Payment mansookh kar di gayi hai.");
            break;

        case VOICE_PROFILE:
            speakTextInternal("Profile muntakhib ki gayi hai.");
            break;

        case VOICE_SETTINGS:
            speakTextInternal("Settings muntakhib ki gayi hain.");
            break;

        case VOICE_HISTORY:
            speakTextInternal("Transaction history muntakhib ki gayi hai.");
            break;

        case VOICE_LANGUAGE_OPTIONS:
            speakTextInternal(
                "Language settings. Ek, English. Do, Hindi. Teen, Urdu. Chaar, Telugu."
            );
            break;

        case VOICE_VOICE_OPTIONS:
            speakTextInternal("Voice settings.");
            break;

        case VOICE_VOLUME_OPTIONS:
            speakTextInternal("Volume settings. Volume level muntakhib karein.");
            break;

        case VOICE_HISTORY_OPTIONS:
            speakTextInternal("Transaction history options.");
            break;

        case VOICE_INVALID_INPUT:
            speakTextInternal("Ghalat input. Dobara koshish karein.");
            break;

        case VOICE_INVALID_UPI:
            speakTextInternal("Ghalat UPI ID. Meherbani karke dobara check karein.");
            break;

        case VOICE_INVALID_AMOUNT:
            speakTextInternal("Ghalat payment amount.");
            break;

        case VOICE_INVALID_NAME:
            speakTextInternal("Ghalat naam. Sirf English letters istemal karein.");
            break;

        case VOICE_INVALID_FINGERPRINT:
            speakTextInternal("Ghalat fingerprint identifier.");
            break;

        case VOICE_CONFIRM:
            speakTextInternal("Meherbani karke tasdeeq karein.");
            break;

        case VOICE_REENTER:
            speakTextInternal("Maloomat dobara darj karein.");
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
            speakTextInternal("Device trust verification kamyab rahi.");
            break;

        case VOICE_NONCE_GENERATED:
            speakTextInternal("Naya security nonce generate hua.");
            break;

        case VOICE_HMAC_VERIFIED:
            speakTextInternal("HMAC signature ki tasdeeq kamyab rahi.");
            break;

        case VOICE_REPLAY_CHECK_PASSED:
            speakTextInternal("Replay protection check kamyab raha.");
            break;

        case VOICE_GOODBYE:
            speakTextInternal("Khuda hafiz. Paylio securely shutdown ho raha hai.");
            break;

        default:
            break;
    }
}

void voiceSpeakTextUR(const char *text)
{
    if(text != NULL)
        speakTextInternal(text);
}

void voiceSpeakCharUR(char character)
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

void voiceSpeakNumberUR(double number)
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