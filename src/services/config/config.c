#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "config.h"

static Config config;

int configInit(void)
{
    FILE *fp = fopen("config.cfg", "r");

    if(fp == NULL)
    {
        printf("ERROR: Cannot open config.cfg\n");
        return 0;
    }

    char line[128];

    while(fgets(line, sizeof(line), fp))
    {
        if(strncmp(line, "LANGUAGE=", 9) == 0)
            sscanf(line + 9, "%7s", config.language);

        else if(strncmp(line, "USERNAME=", 9) == 0)
            sscanf(line + 9, "%63[^\n]", config.username);

        else if(strncmp(line, "UPI=", 4) == 0)
            sscanf(line + 4, "%63[^\n]", config.upi);

        else if(strncmp(line, "VOICE=", 6) == 0)
            sscanf(line + 6, "%7s", config.voice);

        else if(strncmp(line, "VOLUME=", 7) == 0)
            config.volume = atoi(line + 7);
    }

    fclose(fp);

    return 1;
}

const Config* getConfig(void)
{
    return &config;
}