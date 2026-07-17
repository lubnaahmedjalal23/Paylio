#include <stdio.h>
#include "voice.h"

void voiceSpeakTE(VoiceMessage m)
{
    switch(m)
    {
        case VOICE_PLACE_FINGER:
            printf("[VOICE-TE] దయచేసి మీ వేలిని సెన్సార్‌పై ఉంచండి\n");
            break;

        case VOICE_AUTH_SUCCESS:
            printf("[VOICE-TE] ధృవీకరణ విజయవంతమైంది\n");
            break;

        case VOICE_AUTH_FAILED:
            printf("[VOICE-TE] వేలిముద్ర గుర్తించబడలేదు\n");
            break;

        case VOICE_PAYMENT_SUCCESS:
            printf("[VOICE-TE] చెల్లింపు విజయవంతమైంది\n");
            break;

        default:
            printf("[VOICE-TE] ఈ ఫీచర్ అభివృద్ధిలో ఉంది\n");
    }
}