#include "state.h"
#include "setup.h"
#include "auth.h"
#include "home.h"
#include "payment.h"
#include "profile.h"
#include "settings.h"
#include "history.h"

static SystemState currentState = STATE_SETUP;

void changeState(SystemState state)
{
    currentState = state;
}

SystemState getState(void)
{
    return currentState;
}

void runCurrentState(void)
{
    switch(currentState)
    {
        case STATE_SETUP:
            setupWizard();
            break;

        case STATE_AUTH:
            authenticateUser();
            break;

        case STATE_HOME:
            homeMenu();
            break;

        case STATE_PAYMENT:
            paymentMenu();
            break;

        
        case STATE_PROFILE:
            profileMenu();
            break;

        case STATE_SETTINGS:
            settingsMenu();
            break;

        case STATE_HISTORY:
            historyMenu();
            break;
        
        case STATE_SHUTDOWN:
            return;

        default:
            break;
    }
}