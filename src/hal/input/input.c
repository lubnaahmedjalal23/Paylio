#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"


/*--------------------------------------------------*/
/* Clear remaining characters from stdin            */
/*--------------------------------------------------*/

static void clearInputLine(void)
{
    int ch;

    while((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
}


/*--------------------------------------------------*/
/* Read String Input                                */
/*--------------------------------------------------*/

int inputGetString(
    const char *prompt,
    char *buffer,
    size_t size,
    int allowEmpty
)
{
    if(buffer == NULL || size == 0)
        return 0;

    while(1)
    {
        printf("%s", prompt);

        if(fgets(buffer, size, stdin) == NULL)
            return 0;

        /*
         * If no newline was captured, the input was
         * longer than the buffer.
         */
        if(strchr(buffer, '\n') == NULL)
        {
            clearInputLine();
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if(!allowEmpty && strlen(buffer) == 0)
        {
            printf("Input cannot be empty.\n");
            continue;
        }

        return 1;
    }
}


/*--------------------------------------------------*/
/* Numeric Menu Selection                           */
/*--------------------------------------------------*/

int inputGetSelection(int min, int max)
{
    char buffer[64];
    char *endptr;
    long choice;

    while(1)
    {
        printf("\nChoice: ");

        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
            continue;

        if(strchr(buffer, '\n') == NULL)
            clearInputLine();

        buffer[strcspn(buffer, "\n")] = '\0';

        if(strlen(buffer) == 0)
        {
            printf("Input cannot be empty.\n");
            continue;
        }

        choice = strtol(buffer, &endptr, 10);

        if(*endptr != '\0')
        {
            printf("Invalid input. Numbers only.\n");
            continue;
        }

        if(choice < min || choice > max)
        {
            printf(
                "Please enter a number between %d and %d.\n",
                min,
                max
            );

            continue;
        }

        return (int)choice;
    }
}