#ifndef HAPTIC_H
#define HAPTIC_H

typedef enum
{
    HAPTIC_SELECT,

    HAPTIC_SUCCESS,

    HAPTIC_ERROR,

    HAPTIC_AUTH_SUCCESS,

    HAPTIC_PROCESSING,

    HAPTIC_NFC_DETECTED,

    HAPTIC_NOTIFICATION

} HapticEvent;

void hapticPlay(HapticEvent event);

#endif