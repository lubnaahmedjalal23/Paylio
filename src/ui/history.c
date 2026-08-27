#include <stdio.h>

#include "history.h"
#include "transaction.h"
#include "state.h"
#include "voice.h"
#include "input.h"


/*--------------------------------------------------*/
/* Transaction History Menu                         */
/*--------------------------------------------------*/

void historyMenu(void)
{
    printf("\n===========================\n");
    printf("   TRANSACTION HISTORY\n");
    printf("===========================\n");

    voiceSpeak(VOICE_HISTORY);

    /*
     * showTransactions() now controls the history
     * navigation.
     *
     * 1 = next transaction
     * 0 = return to Home
     */
    showTransactions();

    changeState(STATE_HOME);
}

