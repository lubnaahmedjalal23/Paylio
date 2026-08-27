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

void voiceSpeakTE(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_WELCOME:
            speakTextInternal("Paylio ku swagatham.");
            break;

        case VOICE_SETUP:
            speakTextInternal("Paylio setup prarambham avutondi.");
            break;

        case VOICE_SETUP_COMPLETE:
            speakTextInternal("Setup vijayavantanga poorthayindi.");
            break;

        case VOICE_SELECT_LANGUAGE:
            speakTextInternal(
                "Mee bhashanu enchukondi. "
                "Option okati, English. "
                "Option rendu, Hindi. "
                "Option moodu, Urdu. "
                "Option nalugu, Telugu."
            );
            break;

        case VOICE_LANGUAGE_SELECTED:
            speakTextInternal("Bhasha enchukobadindi.");
            break;

        case VOICE_CONFIRM_LANGUAGE:
            speakTextInternal("Enchukunna bhashanu confirm cheyandi.");
            break;

        case VOICE_ENTER_NAME:
            speakTextInternal("Braille keypad dwara mee peru enter cheyandi.");
            break;

        case VOICE_NAME_READBACK:
            speakTextInternal("Meeru enter chesina peru.");
            break;

        case VOICE_CONFIRM_NAME:
            speakTextInternal("Mee peru sari ga undo confirm cheyandi.");
            break;

        case VOICE_REENTER_NAME:
            speakTextInternal("Mee peru malli enter cheyandi.");
            break;

        case VOICE_ENTER_UPI:
            speakTextInternal(
                "Mee UPI ID enter cheyandi. Peru mariyu provider madhya at symbol upayoginchandi."
            );
            break;

        case VOICE_UPI_READBACK:
            speakTextInternal("Meeru enter chesina UPI ID.");
            break;

        case VOICE_CONFIRM_UPI:
            speakTextInternal("Mee UPI ID ni confirm cheyandi.");
            break;

        case VOICE_REENTER_UPI:
            speakTextInternal("Mee UPI ID malli enter cheyandi.");
            break;

        case VOICE_SELECT_PROVIDER:
            speakTextInternal(
                "Payment provider enchukondi. "
                "Option okati, PhonePe. "
                "Option rendu, Google Pay. "
                "Option moodu, BHIM."
            );
            break;

        case VOICE_PROVIDER_SELECTED:
            speakTextInternal("Payment provider enchukobadindi.");
            break;

        case VOICE_CONFIRM_PROVIDER:
            speakTextInternal("Payment provider ni confirm cheyandi.");
            break;

        case VOICE_REGISTER_FINGER:
            speakTextInternal("Oka unique fingerprint identifier enter cheyandi.");
            break;

        case VOICE_FINGERPRINT_REGISTERED:
            speakTextInternal("Fingerprint identifier vijayavantanga register ayindi.");
            break;

        case VOICE_PLACE_FINGER:
            speakTextInternal("Dayachesi sensor pai mee velini unchandi.");
            break;

        case VOICE_AUTH_SUCCESS:
            speakTextInternal("Authentication vijayavantam.");
            break;

        case VOICE_AUTH_FAILED:
            speakTextInternal("Fingerprint gurthincha badaledu.");
            break;

        case VOICE_SESSION_EXPIRED:
            speakTextInternal(
                "Mee secure session expire ayindi. Dayachesi malli authenticate cheyandi."
            );
            break;

        case VOICE_DEVICE_LOCKED:
            speakTextInternal("Device lock ayindi.");
            break;

        case VOICE_HOME:
            speakTextInternal("Home menu.");
            break;

        case VOICE_HOME_OPTIONS:
            speakTextInternal(
                "Home menu options. "
                "Okati, Make Payment. "
                "Rendu, Profile. "
                "Moodu, Settings. "
                "Nalugu, Transaction History. "
                "Aidu, Shutdown."
            );
            break;

        case VOICE_PAYMENT:
            speakTextInternal("Payment select chesaru.");
            break;

        case VOICE_ENTER_MERCHANT:
            speakTextInternal("Merchant UPI ID enter cheyandi.");
            break;

        case VOICE_MERCHANT_READBACK:
            speakTextInternal("Meeru enter chesina merchant UPI ID.");
            break;

        case VOICE_CONFIRM_MERCHANT:
            speakTextInternal("Merchant UPI ID ni confirm cheyandi.");
            break;

        case VOICE_REENTER_MERCHANT:
            speakTextInternal("Merchant UPI ID malli enter cheyandi.");
            break;

        case VOICE_ENTER_AMOUNT:
            speakTextInternal("Payment amount enter cheyandi.");
            break;

        case VOICE_AMOUNT_READBACK:
            speakTextInternal("Meeru enter chesina payment amount.");
            break;

        case VOICE_CONFIRM_AMOUNT:
            speakTextInternal("Payment amount ni confirm cheyandi.");
            break;

        case VOICE_REENTER_AMOUNT:
            speakTextInternal("Payment amount malli enter cheyandi.");
            break;

        case VOICE_CONFIRM_PAYMENT:
            speakTextInternal("Payment ni confirm cheyandi.");
            break;

        case VOICE_PAYMENT_SUMMARY:
            speakTextInternal("Payment summary.");
            break;

        case VOICE_PROCESSING:
            speakTextInternal("Payment secure ga process avutondi.");
            break;

        case VOICE_PAYMENT_APPROVED:
            speakTextInternal("Payment approve ayindi.");
            break;

        case VOICE_PAYMENT_SUCCESS:
            speakTextInternal("Payment vijayavantam.");
            break;

        case VOICE_PAYMENT_FAILED:
            speakTextInternal("Payment fail ayindi.");
            break;

        case VOICE_PAYMENT_CANCELLED:
            speakTextInternal("Payment cancel cheyabadindi.");
            break;

        case VOICE_PROFILE:
            speakTextInternal("Profile select chesaru.");
            break;

        case VOICE_SETTINGS:
            speakTextInternal("Settings select chesaru.");
            break;

        case VOICE_HISTORY:
            speakTextInternal("Transaction history select chesaru.");
            break;

        case VOICE_LANGUAGE_OPTIONS:
            speakTextInternal(
                "Language settings. Okati, English. Rendu, Hindi. Moodu, Urdu. Nalugu, Telugu."
            );
            break;

        case VOICE_VOICE_OPTIONS:
            speakTextInternal("Voice settings.");
            break;

        case VOICE_VOLUME_OPTIONS:
            speakTextInternal("Volume settings. Volume level enchukondi.");
            break;

        case VOICE_HISTORY_OPTIONS:
            speakTextInternal("Transaction history options.");
            break;

        case VOICE_INVALID_INPUT:
            speakTextInternal("Invalid input. Malli try cheyandi.");
            break;

        case VOICE_INVALID_UPI:
            speakTextInternal("Invalid UPI ID. Dayachesi malli check cheyandi.");
            break;

        case VOICE_INVALID_AMOUNT:
            speakTextInternal("Invalid payment amount.");
            break;

        case VOICE_INVALID_NAME:
            speakTextInternal("Invalid name. English letters matrame upayoginchandi.");
            break;

        case VOICE_INVALID_FINGERPRINT:
            speakTextInternal("Invalid fingerprint identifier.");
            break;

        case VOICE_CONFIRM:
            speakTextInternal("Dayachesi confirm cheyandi.");
            break;

        case VOICE_REENTER:
            speakTextInternal("Information malli enter cheyandi.");
            break;

        case VOICE_GO_BACK:
            speakTextInternal("Previous menu ki tirigi velthunnam.");
            break;

        case VOICE_SECURITY_CHECK:
            speakTextInternal("Security verification jarugutondi.");
            break;

        case VOICE_SESSION_VALID:
            speakTextInternal("Secure session valid ga undi.");
            break;

        case VOICE_DEVICE_TRUSTED:
            speakTextInternal("Device trust verification vijayavantam.");
            break;

        case VOICE_NONCE_GENERATED:
            speakTextInternal("Kotha security nonce generate ayindi.");
            break;

        case VOICE_HMAC_VERIFIED:
            speakTextInternal("HMAC signature verification vijayavantam.");
            break;

        case VOICE_REPLAY_CHECK_PASSED:
            speakTextInternal("Replay protection check pass ayindi.");
            break;

        case VOICE_GOODBYE:
            speakTextInternal("Goodbye. Paylio securely shutdown avutondi.");
            break;

        default:
            break;
    }
}

void voiceSpeakTextTE(const char *text)
{
    if(text != NULL)
        speakTextInternal(text);
}

void voiceSpeakCharTE(char character)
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

void voiceSpeakNumberTE(double number)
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