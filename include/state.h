#ifndef STATE_H
#define STATE_H

typedef enum
{
    STATE_SETUP,
    STATE_AUTH,
    STATE_HOME,
    STATE_PAYMENT,
    STATE_SETTINGS,
    STATE_PROFILE,
    STATE_HISTORY,
    STATE_SHUTDOWN,
    

} SystemState;

void changeState(SystemState state);

SystemState getState(void);

void runCurrentState(void);

#endif