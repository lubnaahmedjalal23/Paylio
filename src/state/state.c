#include <stdio.h>
#include "state.h"

void runStateMachine(void)
{
    SystemState state = STATE_BOOT;

    while (1)//An infinite loop.
//Embedded systems usually run continuously until they are powered off.
    {
        switch (state)// A switch chooses which block of code to execute based on a value.
        {
            case STATE_BOOT:
                printf("State : BOOT\n");
                state = STATE_LANGUAGE;
                break;

            case STATE_LANGUAGE:
                printf("State : LANGUAGE\n");
                state = STATE_AUTHENTICATION;
                break;

            case STATE_AUTHENTICATION:
                printf("State : AUTHENTICATION\n");
                state = STATE_HOME;
                break;

            case STATE_HOME:
                printf("State : HOME\n");
                state = STATE_PAYMENT;
                break;

            case STATE_PAYMENT:
                printf("State : PAYMENT\n");
                state = STATE_SUCCESS;
                break;

            case STATE_SUCCESS:
                printf("State : SUCCESS\n");
                return;
        }
    }
}