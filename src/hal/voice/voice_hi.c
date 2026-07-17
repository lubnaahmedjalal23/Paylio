#include <stdio.h>
#include "voice.h"

void voiceSpeakHI(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_PLACE_FINGER:
            printf("[VOICE-HI] कृपया अपनी उंगली सेंसर पर रखें\n");
            break;

        case VOICE_AUTH_SUCCESS:
            printf("[VOICE-HI] प्रमाणीकरण सफल रहा\n");
            break;

        case VOICE_AUTH_FAILED:
            printf("[VOICE-HI] फिंगरप्रिंट पहचान में नहीं आया\n");
            break;

        case VOICE_PAYMENT_SUCCESS:
            printf("[VOICE-HI] भुगतान सफल रहा\n");
            break;

        default:
            printf("[VOICE-HI] सुविधा निर्माणाधीन है\n");
    }
}