#include <string.h>

#include "voice.h"
#include "config.h"

void voiceSpeakEN(VoiceMessage message);
void voiceSpeakHI(VoiceMessage message);
void voiceSpeakUR(VoiceMessage message);
void voiceSpeakTE(VoiceMessage message);

void voiceSpeak(VoiceMessage message)
{
    const Config *cfg = getConfig();

    if(strcmp(cfg->language,"EN")==0)
    {
        voiceSpeakEN(message);
        return;
    }

    if(strcmp(cfg->language,"HI")==0)
    {
        voiceSpeakHI(message);
        return;
    }

    if(strcmp(cfg->language,"UR")==0)
    {
        voiceSpeakUR(message);
        return;
    }

    if(strcmp(cfg->language,"TE")==0)
    {
        voiceSpeakTE(message);
        return;
    }

    voiceSpeakEN(message);
}