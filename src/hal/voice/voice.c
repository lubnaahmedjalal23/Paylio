#include <string.h>

#include "voice.h"
#include "config.h"


/* =========================================================
   Language-specific fixed-message handlers
   ========================================================= */

void voiceSpeakEN(VoiceMessage message);
void voiceSpeakHI(VoiceMessage message);
void voiceSpeakUR(VoiceMessage message);
void voiceSpeakTE(VoiceMessage message);


/* =========================================================
   Language-specific dynamic speech handlers
   ========================================================= */

void voiceSpeakTextEN(const char *text);
void voiceSpeakTextHI(const char *text);
void voiceSpeakTextUR(const char *text);
void voiceSpeakTextTE(const char *text);

void voiceSpeakCharEN(char character);
void voiceSpeakCharHI(char character);
void voiceSpeakCharUR(char character);
void voiceSpeakCharTE(char character);

void voiceSpeakNumberEN(double number);
void voiceSpeakNumberHI(double number);
void voiceSpeakNumberUR(double number);
void voiceSpeakNumberTE(double number);


/* =========================================================
   Fixed Voice Message Dispatcher
   ========================================================= */

void voiceSpeak(VoiceMessage message)
{
    const Config *cfg = getConfig();

    if(strcmp(cfg->language, "EN") == 0)
    {
        voiceSpeakEN(message);
        return;
    }

    if(strcmp(cfg->language, "HI") == 0)
    {
        voiceSpeakHI(message);
        return;
    }

    if(strcmp(cfg->language, "UR") == 0)
    {
        voiceSpeakUR(message);
        return;
    }

    if(strcmp(cfg->language, "TE") == 0)
    {
        voiceSpeakTE(message);
        return;
    }

    /* Safe fallback */
    voiceSpeakEN(message);
}


/* =========================================================
   Dynamic Text Dispatcher
   ========================================================= */

void voiceSpeakText(const char *text)
{
    if(text == NULL)
        return;

    const Config *cfg = getConfig();

    if(strcmp(cfg->language, "EN") == 0)
    {
        voiceSpeakTextEN(text);
        return;
    }

    if(strcmp(cfg->language, "HI") == 0)
    {
        voiceSpeakTextHI(text);
        return;
    }

    if(strcmp(cfg->language, "UR") == 0)
    {
        voiceSpeakTextUR(text);
        return;
    }

    if(strcmp(cfg->language, "TE") == 0)
    {
        voiceSpeakTextTE(text);
        return;
    }

    voiceSpeakTextEN(text);
}


/* =========================================================
   Character Dispatcher
   ========================================================= */

void voiceSpeakChar(char character)
{
    const Config *cfg = getConfig();

    if(strcmp(cfg->language, "EN") == 0)
    {
        voiceSpeakCharEN(character);
        return;
    }

    if(strcmp(cfg->language, "HI") == 0)
    {
        voiceSpeakCharHI(character);
        return;
    }

    if(strcmp(cfg->language, "UR") == 0)
    {
        voiceSpeakCharUR(character);
        return;
    }

    if(strcmp(cfg->language, "TE") == 0)
    {
        voiceSpeakCharTE(character);
        return;
    }

    voiceSpeakCharEN(character);
}


/* =========================================================
   Number Dispatcher
   ========================================================= */

void voiceSpeakNumber(double number)
{
    const Config *cfg = getConfig();

    if(strcmp(cfg->language, "EN") == 0)
    {
        voiceSpeakNumberEN(number);
        return;
    }

    if(strcmp(cfg->language, "HI") == 0)
    {
        voiceSpeakNumberHI(number);
        return;
    }

    if(strcmp(cfg->language, "UR") == 0)
    {
        voiceSpeakNumberUR(number);
        return;
    }

    if(strcmp(cfg->language, "TE") == 0)
    {
        voiceSpeakNumberTE(number);
        return;
    }

    voiceSpeakNumberEN(number);
}