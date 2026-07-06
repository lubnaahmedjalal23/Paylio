#include <stdio.h>
#include "boot.h"
#include"ui.h"

void bootSystem(void)
{
    printf("Powering ON Paylio..\n");
    printf("Initializing System...\n");
    printf("Loading Drivers...\n");
    printf("Loading Services...\n\n");

    showWelcomeScreen();
}