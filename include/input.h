#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

/*
 * Generic text input.
 *
 * Returns:
 * 1 = successful input
 * 0 = EOF/input failure
 */
int inputGetString(
    const char *prompt,
    char *buffer,
    size_t size,
    int allowEmpty
);

/*
 * Numeric selection.
 *
 * Returns a valid value between min and max.
 */
int inputGetSelection(
    int min,
    int max
);

/*
 * Navigation commands used by menus.
 *
 * The current Linux simulator accepts:
 *
 *   1 = confirm/select
 *   2 = re-enter/cancel where applicable
 *   0 = back
 *
 * The future LVGL/six-dot Braille layer can map
 * the physical Braille shortcut to INPUT_BACK.
 */
#define INPUT_BACK 0

#endif