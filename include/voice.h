#ifndef VOICE_H
#define VOICE_H

typedef enum
{
    /* =========================
       GENERAL
       ========================= */

    VOICE_WELCOME,

    /* =========================
       SETUP
       ========================= */

    VOICE_SETUP,
    VOICE_SETUP_COMPLETE,

    VOICE_SELECT_LANGUAGE,
    VOICE_LANGUAGE_SELECTED,
    VOICE_CONFIRM_LANGUAGE,

    VOICE_ENTER_NAME,
    VOICE_NAME_READBACK,
    VOICE_CONFIRM_NAME,
    VOICE_REENTER_NAME,

    VOICE_ENTER_UPI,
    VOICE_UPI_READBACK,
    VOICE_CONFIRM_UPI,
    VOICE_REENTER_UPI,

    VOICE_SELECT_PROVIDER,
    VOICE_PROVIDER_SELECTED,
    VOICE_CONFIRM_PROVIDER,

    VOICE_REGISTER_FINGER,
    VOICE_FINGERPRINT_REGISTERED,

    /* =========================
       AUTHENTICATION
       ========================= */

    VOICE_PLACE_FINGER,
    VOICE_AUTH_SUCCESS,
    VOICE_AUTH_FAILED,
    VOICE_SESSION_EXPIRED,
    VOICE_DEVICE_LOCKED,

    /* =========================
       HOME
       ========================= */

    VOICE_HOME,
    VOICE_HOME_OPTIONS,

    /* =========================
       PAYMENT
       ========================= */

    VOICE_PAYMENT,
    VOICE_ENTER_MERCHANT,
    VOICE_MERCHANT_READBACK,
    VOICE_CONFIRM_MERCHANT,
    VOICE_REENTER_MERCHANT,

    VOICE_ENTER_AMOUNT,
    VOICE_AMOUNT_READBACK,
    VOICE_CONFIRM_AMOUNT,
    VOICE_REENTER_AMOUNT,

    VOICE_CONFIRM_PAYMENT,
    VOICE_PAYMENT_SUMMARY,

    VOICE_PROCESSING,
    VOICE_PAYMENT_APPROVED,
    VOICE_PAYMENT_SUCCESS,
    VOICE_PAYMENT_FAILED,
    VOICE_PAYMENT_CANCELLED,

    /* =========================
       OTHER MENUS
       ========================= */

    VOICE_PROFILE,
    VOICE_SETTINGS,
    VOICE_HISTORY,

    VOICE_LANGUAGE_OPTIONS,
    VOICE_VOICE_OPTIONS,
    VOICE_VOLUME_OPTIONS,
    VOICE_HISTORY_OPTIONS,

    /* =========================
       VALIDATION / ERRORS
       ========================= */

    VOICE_INVALID_INPUT,
    VOICE_INVALID_UPI,
    VOICE_INVALID_AMOUNT,
    VOICE_INVALID_NAME,
    VOICE_INVALID_FINGERPRINT,

    VOICE_CONFIRM,
    VOICE_REENTER,
    VOICE_GO_BACK,

    /* =========================
       SECURITY
       ========================= */

    VOICE_SECURITY_CHECK,
    VOICE_SESSION_VALID,
    VOICE_DEVICE_TRUSTED,
    VOICE_NONCE_GENERATED,
    VOICE_HMAC_VERIFIED,
    VOICE_REPLAY_CHECK_PASSED,

    /* =========================
       SHUTDOWN
       ========================= */

    VOICE_GOODBYE

} VoiceMessage;


/*
 * Speak a predefined Paylio voice message.
 */
void voiceSpeak(VoiceMessage message);


/*
 * Speak dynamically generated text.
 *
 * Used for:
 *   - names
 *   - UPI IDs
 *   - merchant names
 *   - transaction information
 *   - other runtime values
 */
void voiceSpeakText(const char *text);


/*
 * Speak one character immediately after
 * the user enters a Braille character.
 */
void voiceSpeakChar(char character);


/*
 * Speak a numeric value.
 *
 * Used for:
 *   - menu selections
 *   - payment amounts
 *   - transaction values
 *   - numeric identifiers
 */
void voiceSpeakNumber(double number);

#endif