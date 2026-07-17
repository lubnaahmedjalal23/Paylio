#include <stdio.h>
#include "voice.h"

void voiceSpeakEN(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_WELCOME: printf("[VOICE-EN] Welcome to Paylio\n"); break;
        case VOICE_SETUP: printf("[VOICE-EN] Starting Setup\n"); break;
        case VOICE_SETUP_COMPLETE: printf("[VOICE-EN] Setup Completed\n"); break;
        case VOICE_SELECT_LANGUAGE: printf("[VOICE-EN] Select Language\n"); break;
        case VOICE_ENTER_NAME: printf("[VOICE-EN] Enter Your Name\n"); break;
        case VOICE_ENTER_UPI: printf("[VOICE-EN] Enter Your UPI ID\n"); break;
        case VOICE_SELECT_PROVIDER: printf("[VOICE-EN] Select Payment Provider\n"); break;
        case VOICE_REGISTER_FINGER: printf("[VOICE-EN] Register Fingerprint\n"); break;
        case VOICE_PLACE_FINGER: printf("[VOICE-EN] Please Place Your Finger\n"); break;
        case VOICE_AUTH_SUCCESS: printf("[VOICE-EN] Authentication Successful\n"); break;
        case VOICE_AUTH_FAILED: printf("[VOICE-EN] Fingerprint Not Recognized\n"); break;
        case VOICE_SESSION_EXPIRED:printf("[VOICE-EN] Session Expired. Please authenticate again.\n");break;
        case VOICE_DEVICE_LOCKED: printf("[VOICE-EN] Device Locked\n"); break;
        case VOICE_HOME: printf("[VOICE-EN] Home Menu\n"); break;
        case VOICE_PAYMENT: printf("[VOICE-EN] Payment Selected\n"); break;
        case VOICE_ENTER_MERCHANT: printf("[VOICE-EN] Tap NFC or Enter Merchant UPI\n"); break;
        case VOICE_ENTER_AMOUNT: printf("[VOICE-EN] Enter Amount\n"); break;
        case VOICE_CONFIRM_PAYMENT: printf("[VOICE-EN] Confirm Payment\n"); break;
        case VOICE_PROCESSING: printf("[VOICE-EN] Processing Payment\n"); break;
        case VOICE_PAYMENT_APPROVED: printf("[VOICE-EN] Payment Approved\n"); break;
        case VOICE_PAYMENT_SUCCESS: printf("[VOICE-EN] Payment Successful\n"); break;
        case VOICE_PAYMENT_FAILED: printf("[VOICE-EN] Payment Failed\n"); break;
        case VOICE_PAYMENT_CANCELLED: printf("[VOICE-EN] Payment Cancelled\n"); break;
        case VOICE_PROFILE: printf("[VOICE-EN] Profile\n"); break;
        case VOICE_SETTINGS: printf("[VOICE-EN] Settings\n"); break;
        case VOICE_HISTORY: printf("[VOICE-EN] Transaction History\n"); break;
        case VOICE_INVALID_INPUT: printf("[VOICE-EN] Invalid Input\n"); break;
        case VOICE_INVALID_UPI: printf("[VOICE-EN] Invalid UPI ID\n"); break;
        case VOICE_INVALID_AMOUNT: printf("[VOICE-EN] Invalid Amount\n"); break;
        case VOICE_GOODBYE: printf("[VOICE-EN] Goodbye\n"); break;
    }
}