#include <stdio.h>
#include "input.h"

int inputGetSelection(int min, int max)
{
    int choice;

    while (1)
    {
        printf("\nChoice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        if (choice >= min && choice <= max)
            return choice;

        printf("Please enter a number between %d and %d.\n", min, max);
    }
}