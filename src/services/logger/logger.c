#include <stdio.h>
#include <time.h>
#include "logger.h"

void loggerInit(void)
{
    printf("[LOGGER] Logger Initialized\n");
}

void logMessage(const char *message)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    printf("[%02d:%02d:%02d] %s\n",
           t->tm_hour,
           t->tm_min,
           t->tm_sec,
           message);
}