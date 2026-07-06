#ifndef STATE_H
#define STATE_H

typedef enum
{
    STATE_BOOT,
    STATE_LANGUAGE,
    STATE_AUTHENTICATION,
    STATE_HOME,
    STATE_PAYMENT,
    STATE_SUCCESS
} SystemState;

void runStateMachine(void);

#endif