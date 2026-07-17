#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "input.h"

int inputGetSelection(int min, int max)
{
    char buffer[64];

    char *endptr;

    long choice;

    while(1)
    {
        printf("\nChoice: ");

        if(fgets(buffer,sizeof(buffer),stdin)==NULL)
            continue;

        buffer[strcspn(buffer,"\n")] = '\0';

        if(strlen(buffer)==0)
        {
            printf("Input cannot be empty.\n");
            continue;
        }

        choice = strtol(buffer,&endptr,10);

        /* Entire string must be consumed */
        if(*endptr!='\0')
        {
            printf("Invalid input. Numbers only.\n");
            continue;
        }

        if(choice < min || choice > max)
        {
            printf("Please enter a number between %d and %d.\n",
                   min,
                   max);
            continue;
        }

        return (int)choice;
    }
}