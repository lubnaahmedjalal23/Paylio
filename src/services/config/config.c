#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"

static Config config;

int configInit(void)
{
    FILE *fp = fopen("config.cfg", "r");

    if (fp == NULL)
    {
        return 0;
    }

    char line[128];

    while (fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, "INITIALIZED=", 12) == 0)
            config.initialized = atoi(line + 12);

        else if (strncmp(line, "LANGUAGE=", 9) == 0)
            sscanf(line + 9, "%7s", config.language);

        else if (strncmp(line, "USERNAME=", 9) == 0)
            sscanf(line + 9, "%63[^\n]", config.username);

        else if (strncmp(line, "UPI=", 4) == 0)
            sscanf(line + 4, "%63[^\n]", config.upi);

        else if (strncmp(line, "PROVIDER=", 9) == 0)
            sscanf(line + 9, "%31s", config.provider);

        else if (strncmp(line, "FINGERPRINT=", 12) == 0)
            sscanf(line + 12, "%63s", config.fingerprint);

        else if (strncmp(line, "VOICE=", 6) == 0)
            sscanf(line + 6, "%7s", config.voice);

        else if (strncmp(line, "VOLUME=", 7) == 0)
            config.volume = atoi(line + 7);
    }

    fclose(fp);
    return 1;
}

int configSave(void)
{
    FILE *fp = fopen("config.cfg", "w");

    if (fp == NULL)
    {
        return 0;
    }

    fprintf(fp, "INITIALIZED=%d\n", config.initialized);
    fprintf(fp, "LANGUAGE=%s\n", config.language);
    fprintf(fp, "USERNAME=%s\n", config.username);
    fprintf(fp, "UPI=%s\n", config.upi);
    fprintf(fp, "PROVIDER=%s\n", config.provider);
    fprintf(fp, "FINGERPRINT=%s\n", config.fingerprint);
    fprintf(fp, "VOICE=%s\n", config.voice);
    fprintf(fp, "VOLUME=%d\n", config.volume);

    fclose(fp);
    return 1;
}

void configSetLanguage(const char *language)
{
    strncpy(config.language, language, sizeof(config.language) - 1);
    config.language[sizeof(config.language) - 1] = '\0';
}

void configSetUsername(const char *username)
{
    strncpy(config.username, username, MAX_STRING - 1);
    config.username[MAX_STRING - 1] = '\0';
}

void configSetUPI(const char *upi)
{
    strncpy(config.upi, upi, MAX_STRING - 1);
    config.upi[MAX_STRING - 1] = '\0';
}

void configSetProvider(const char *provider)
{
    strncpy(config.provider, provider, sizeof(config.provider) - 1);
    config.provider[sizeof(config.provider) - 1] = '\0';
}

void configSetFingerprint(const char *fingerprint)
{
    strncpy(config.fingerprint, fingerprint, sizeof(config.fingerprint) - 1);
    config.fingerprint[sizeof(config.fingerprint) - 1] = '\0';
}

void configSetInitialized(int value)
{
    config.initialized = value;
}

const Config *getConfig(void)
{
    return &config;
}