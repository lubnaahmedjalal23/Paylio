#include <stdio.h>
#include <stdlib.h>

#include "voice.h"


/* ============================================================
 * Internal Speech Engine
 * ============================================================ */

static void speakTextInternal(const char *text)
{
    char command[1024];

    if(text == NULL)
        return;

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


/* ============================================================
 * English Fixed Voice Messages
 * ============================================================ */

void voiceSpeakEN(VoiceMessage m)
{
    switch(m)
    {

        /* ----------------------------------------------------
         * GENERAL
         * ---------------------------------------------------- */

        case VOICE_WELCOME:
            speakTextInternal(
                "Welcome to Paylio."
            );
            break;


        /* ----------------------------------------------------
         * SETUP
         * ---------------------------------------------------- */

        case VOICE_SETUP:
            speakTextInternal(
                "Starting Paylio setup."
            );
            break;

        case VOICE_SETUP_COMPLETE:
            speakTextInternal(
                "Setup completed successfully."
            );
            break;


        /* ----------------------------------------------------
         * LANGUAGE
         * ---------------------------------------------------- */

        case VOICE_SELECT_LANGUAGE:
            speakTextInternal(
                "Please select your language. "
                "Press 1 for English. "
                "Press 2 for Hindi. "
                "Press 3 for Urdu. "
                "Press 4 for Telugu."
            );
            break;

        case VOICE_LANGUAGE_SELECTED:
            speakTextInternal(
                "Language selected."
            );
            break;

        case VOICE_CONFIRM_LANGUAGE:
            speakTextInternal(
                "Press 1 to confirm this language. "
                "Press 2 to select another language."
            );
            break;


        /* ----------------------------------------------------
         * NAME
         * ---------------------------------------------------- */

        case VOICE_ENTER_NAME:
            speakTextInternal(
                "Please enter your name using the Braille keypad."
            );
            break;

        case VOICE_NAME_READBACK:
            speakTextInternal(
                "Your entered name is."
            );
            break;

        case VOICE_CONFIRM_NAME:
            speakTextInternal(
                "Press 1 to confirm your name. "
                "Press 2 to enter your name again."
            );
            break;

        case VOICE_REENTER_NAME:
            speakTextInternal(
                "Please enter your name again."
            );
            break;


        /* ----------------------------------------------------
         * UPI
         * ---------------------------------------------------- */

        case VOICE_ENTER_UPI:
            speakTextInternal(
                "Please enter your UPI ID using the Braille keypad. "
                "Use the at symbol between the name and provider."
            );
            break;

        case VOICE_UPI_READBACK:
            speakTextInternal(
                "Your entered UPI ID is."
            );
            break;

        case VOICE_CONFIRM_UPI:
            speakTextInternal(
                "Press 1 to confirm your UPI ID. "
                "Press 2 to enter it again."
            );
            break;

        case VOICE_REENTER_UPI:
            speakTextInternal(
                "Please enter your UPI ID again."
            );
            break;


        /* ----------------------------------------------------
         * PROVIDER
         * ---------------------------------------------------- */

        case VOICE_SELECT_PROVIDER:
            speakTextInternal(
                "Please select your payment provider. "
                "Press 1 for PhonePe. "
                "Press 2 for Google Pay. "
                "Press 3 for BHIM."
            );
            break;

        case VOICE_PROVIDER_SELECTED:
            speakTextInternal(
                "Payment provider selected."
            );
            break;

        case VOICE_CONFIRM_PROVIDER:
            speakTextInternal(
                "Press 1 to confirm your payment provider. "
                "Press 2 to select another provider."
            );
            break;


        /* ----------------------------------------------------
         * FINGERPRINT REGISTRATION
         * ---------------------------------------------------- */

        case VOICE_REGISTER_FINGER:
            speakTextInternal(
                "Please register your fingerprint identifier."
            );
            break;

        case VOICE_FINGERPRINT_REGISTERED:
            speakTextInternal(
                "Fingerprint identifier registered successfully."
            );
            break;


        /* ----------------------------------------------------
         * AUTHENTICATION
         * ---------------------------------------------------- */

        case VOICE_PLACE_FINGER:
            speakTextInternal(
                "Please place your finger on the fingerprint sensor."
            );
            break;

        case VOICE_AUTH_SUCCESS:
            speakTextInternal(
                "Authentication successful."
            );
            break;

        case VOICE_AUTH_FAILED:
            speakTextInternal(
                "Fingerprint not recognized. "
                "Please try again."
            );
            break;

        case VOICE_SESSION_EXPIRED:
            speakTextInternal(
                "Your secure session has expired. "
                "Please authenticate again."
            );
            break;

        case VOICE_DEVICE_LOCKED:
            speakTextInternal(
                "The device is locked."
            );
            break;


        /* ----------------------------------------------------
         * HOME
         * ---------------------------------------------------- */

        case VOICE_HOME:
            speakTextInternal(
                "Home menu."
            );
            break;

        case VOICE_HOME_OPTIONS:
            speakTextInternal(
                "Home menu options. "
                "Press 1 for Make Payment. "
                "Press 2 for Profile. "
                "Press 3 for Settings. "
                "Press 4 for Transaction History. "
                "Press 5 to Shutdown."
            );
            break;


        /* ----------------------------------------------------
         * PAYMENT
         * ---------------------------------------------------- */

        case VOICE_PAYMENT:
            speakTextInternal(
                "Payment selected."
            );
            break;

        case VOICE_ENTER_MERCHANT:
            speakTextInternal(
                "Please enter the merchant UPI ID using the Braille keypad."
            );
            break;

        case VOICE_MERCHANT_READBACK:
            speakTextInternal(
                "The merchant UPI ID entered is."
            );
            break;

        case VOICE_CONFIRM_MERCHANT:
            speakTextInternal(
                "Press 1 to confirm the merchant UPI ID. "
                "Press 2 to enter the merchant UPI ID again."
            );
            break;

        case VOICE_REENTER_MERCHANT:
            speakTextInternal(
                "Please enter the merchant UPI ID again."
            );
            break;


        /* ----------------------------------------------------
         * AMOUNT
         * ---------------------------------------------------- */

        case VOICE_ENTER_AMOUNT:
            speakTextInternal(
                "Please enter the payment amount using the Braille keypad."
            );
            break;

        case VOICE_AMOUNT_READBACK:
            speakTextInternal(
                "The payment amount entered is."
            );
            break;

        case VOICE_CONFIRM_AMOUNT:
            speakTextInternal(
                "Press 1 to confirm the payment amount. "
                "Press 2 to enter the amount again."
            );
            break;

        case VOICE_REENTER_AMOUNT:
            speakTextInternal(
                "Please enter the payment amount again."
            );
            break;


        /* ----------------------------------------------------
         * FINAL PAYMENT CONFIRMATION
         * ---------------------------------------------------- */

        case VOICE_PAYMENT_SUMMARY:
            speakTextInternal(
                "Payment summary."
            );
            break;

        case VOICE_CONFIRM_PAYMENT:
            speakTextInternal(
                "Press 1 to authorize this payment. "
                "Press 2 to cancel the payment."
            );
            break;


        /* ----------------------------------------------------
         * PAYMENT STATUS
         * ---------------------------------------------------- */

        case VOICE_PROCESSING:
            speakTextInternal(
                "Processing payment securely."
            );
            break;

        case VOICE_PAYMENT_APPROVED:
            speakTextInternal(
                "Payment approved."
            );
            break;

        case VOICE_PAYMENT_SUCCESS:
            speakTextInternal(
                "Payment successful."
            );
            break;

        case VOICE_PAYMENT_FAILED:
            speakTextInternal(
                "Payment failed."
            );
            break;

        case VOICE_PAYMENT_CANCELLED:
            speakTextInternal(
                "Payment cancelled."
            );
            break;


        /* ----------------------------------------------------
         * PROFILE
         * ---------------------------------------------------- */

        case VOICE_PROFILE:
            speakTextInternal(
                "Profile selected."
            );
            break;


        /* ----------------------------------------------------
         * SETTINGS
         * ---------------------------------------------------- */

        case VOICE_SETTINGS:
            speakTextInternal(
                "Settings selected."
            );
            break;

        case VOICE_LANGUAGE_OPTIONS:
            speakTextInternal(
                "Language settings. "
                "Press 1 for English. "
                "Press 2 for Hindi. "
                "Press 3 for Urdu. "
                "Press 4 for Telugu. "
                "Press 5 to return to settings."
            );
            break;

        case VOICE_VOICE_OPTIONS:
            speakTextInternal(
                "Voice settings. "
                "Press 1 to turn voice on. "
                "Press 2 to turn voice off. "
                "Press 3 to return to settings."
            );
            break;

        case VOICE_VOLUME_OPTIONS:
            speakTextInternal(
                "Volume settings. "
                "Enter a volume level from 0 to 10. "
                "Use the back shortcut to return to settings."
            );
            break;


        /* ----------------------------------------------------
         * HISTORY
         * ---------------------------------------------------- */

        case VOICE_HISTORY:
            speakTextInternal(
                "Transaction history selected."
            );
            break;

        case VOICE_HISTORY_OPTIONS:
            speakTextInternal(
                "Transaction history."
            );
            break;


        /* ----------------------------------------------------
         * VALIDATION
         * ---------------------------------------------------- */

        case VOICE_INVALID_INPUT:
            speakTextInternal(
                "Invalid input. Please try again."
            );
            break;

        case VOICE_INVALID_UPI:
            speakTextInternal(
                "Invalid UPI ID. "
                "Please check the characters and try again."
            );
            break;

        case VOICE_INVALID_AMOUNT:
            speakTextInternal(
                "Invalid payment amount. "
                "Please enter a valid amount."
            );
            break;

        case VOICE_INVALID_NAME:
            speakTextInternal(
                "Invalid name. "
                "Please enter a valid name."
            );
            break;

        case VOICE_INVALID_FINGERPRINT:
            speakTextInternal(
                "Invalid fingerprint identifier. "
                "Please enter a valid unique identifier."
            );
            break;


        /* ----------------------------------------------------
         * GENERAL NAVIGATION
         * ---------------------------------------------------- */

        case VOICE_CONFIRM:
            speakTextInternal(
                "Please confirm."
            );
            break;

        case VOICE_REENTER:
            speakTextInternal(
                "Please enter the information again."
            );
            break;

        case VOICE_GO_BACK:
            speakTextInternal(
                "Returning to the previous menu."
            );
            break;


        /* ----------------------------------------------------
         * SECURITY
         * ---------------------------------------------------- */

        case VOICE_SECURITY_CHECK:
            speakTextInternal(
                "Performing security verification."
            );
            break;

        case VOICE_SESSION_VALID:
            speakTextInternal(
                "Secure session is valid."
            );
            break;

        case VOICE_DEVICE_TRUSTED:
            speakTextInternal(
                "Device trust verification successful."
            );
            break;

        case VOICE_NONCE_GENERATED:
            speakTextInternal(
                "Fresh security nonce generated."
            );
            break;

        case VOICE_HMAC_VERIFIED:
            speakTextInternal(
                "HMAC signature verified successfully."
            );
            break;

        case VOICE_REPLAY_CHECK_PASSED:
            speakTextInternal(
                "Replay protection check passed."
            );
            break;


        /* ----------------------------------------------------
         * SHUTDOWN
         * ---------------------------------------------------- */

        case VOICE_GOODBYE:
            speakTextInternal(
                "Goodbye. Paylio is shutting down securely."
            );
            break;


        default:
            break;
    }
}


/* ============================================================
 * Dynamic Text
 * ============================================================ */

void voiceSpeakTextEN(const char *text)
{
    if(text != NULL)
        speakTextInternal(text);
}


/* ============================================================
 * Character Readback
 * ============================================================ */

void voiceSpeakCharEN(char character)
{
    char text[128];

    switch(character)
    {
        case '@':
            snprintf(
                text,
                sizeof(text),
                "at"
            );
            break;

        case '.':
            snprintf(
                text,
                sizeof(text),
                "dot"
            );
            break;

        case ',':
            snprintf(
                text,
                sizeof(text),
                "comma"
            );
            break;

        case '-':
            snprintf(
                text,
                sizeof(text),
                "hyphen"
            );
            break;

        case '_':
            snprintf(
                text,
                sizeof(text),
                "underscore"
            );
            break;

        case ' ':
            snprintf(
                text,
                sizeof(text),
                "space"
            );
            break;

        default:
            snprintf(
                text,
                sizeof(text),
                "%c",
                character
            );
            break;
    }

    speakTextInternal(text);
}


/* ============================================================
 * Number Readback
 * ============================================================ */

void voiceSpeakNumberEN(double number)
{
    char text[128];

    snprintf(
        text,
        sizeof(text),
        "%.2f",
        number
    );

    speakTextInternal(text);
}