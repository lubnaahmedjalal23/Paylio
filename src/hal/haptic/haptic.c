#include <stdio.h>

#include "haptic.h"

void hapticPlay(HapticEvent event)
{
    switch(event)
    {
        case HAPTIC_SELECT:

            printf("[HAPTIC] •\n");

            break;

        case HAPTIC_SUCCESS:

            printf("[HAPTIC] ━━━━━\n");

            break;

        case HAPTIC_ERROR:

            printf("[HAPTIC] • • •\n");

            break;

        case HAPTIC_AUTH_SUCCESS:

            printf("[HAPTIC] • ━\n");

            break;

        case HAPTIC_PROCESSING:

            printf("[HAPTIC] ━ • ━\n");

            break;

        case HAPTIC_NFC_DETECTED:

            printf("[HAPTIC] • •\n");

            break;

        case HAPTIC_NOTIFICATION:

            printf("[HAPTIC] • ━ •\n");

            break;
    }
}