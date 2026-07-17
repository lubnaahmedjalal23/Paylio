#ifndef CONFIG_H
#define CONFIG_H

#define MAX_STRING 64

typedef struct
{
    int initialized;

    char language[8];

    char username[MAX_STRING];

    char upi[MAX_STRING];

    char provider[32];

    char fingerprint[64];
    char deviceToken[32];
    char deviceSecret[65];

    char voice[8];
    int voiceEnabled;

    int volume;

} Config;

int configInit(void);
int configSave(void);

void configSetLanguage(const char *language);
void configSetUsername(const char *username);
void configSetUPI(const char *upi);
void configSetProvider(const char *provider);
void configSetFingerprint(const char *fingerprint);
void configSetDeviceToken(const char *token);
void configSetInitialized(int value);

const Config *getConfig(void);

#endif