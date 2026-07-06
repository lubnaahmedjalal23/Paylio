#ifndef CONFIG_H
#define CONFIG_H

#define MAX_STRING 64

typedef struct
{
    char language[8];
    char username[MAX_STRING];
    char upi[MAX_STRING];
    char voice[8];
    int volume;
} Config;

int configInit(void);

const Config* getConfig(void);

#endif