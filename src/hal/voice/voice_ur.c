#include <stdio.h>
#include "voice.h"

void voiceSpeakUR(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_PLACE_FINGER:
            printf("[VOICE-UR] براہ کرم اپنی انگلی سینسر پر رکھیں\n");
            break;

        case VOICE_AUTH_SUCCESS:
            printf("[VOICE-UR] تصدیق کامیاب رہی\n");
            break;

        case VOICE_AUTH_FAILED:
            printf("[VOICE-UR] فنگر پرنٹ کی تصدیق ناکام رہی\n");
            break;

        case VOICE_PAYMENT_SUCCESS:
            printf("[VOICE-UR] ادائیگی کامیاب رہی\n");
            break;

        default:
            printf("[VOICE-UR] یہ فیچر زیر تعمیر ہے\n");
    }
}