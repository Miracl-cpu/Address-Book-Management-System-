#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

/* Actual instantiation of the global variables defined in contact.h */
Contact addressBook[MAX_CONTACTS];
int contactCount = 0;

int main()
{
    int choice;
    char buffer[50];

    /* Pull permanent data from the hard drive into RAM before doing anything else */
    loadContacts();

    /* Infinite loop to run the interactive menu until the user exits */
    do
    {
        printf("\n====================================\n");
        printf("      ADDRESS BOOK MENU (%d/100)\n", contactCount);
        printf("====================================\n");
        printf("1. Create Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List All Contacts\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");

        /* * Strict Input Capture: Using fgets instead of scanf prevents
         * buffer overflow errors if the user mashes the keyboard.
         */
        if (!fgets(buffer, sizeof(buffer), stdin))
            continue;
        buffer[strcspn(buffer, "\n")] = 0;

        /* Reject anything longer than a single character */
        if (strlen(buffer) != 1)
        {
            printf("\nError: Please enter exactly ONE number (1-6).\n");
            continue;
        }

        /* Convert the character to an integer value */
        choice = buffer[0] - '0';

        switch (choice)
        {
        case 1:
            createContact();
            break;
        case 2:
            searchContact();
            break;
        case 3:
            editContact();
            break;
        case 4:
            deleteContact();
            break;
        case 5:
            listContacts();
            break;
        case 6:
            /* Lock the RAM data back into permanent storage */
            saveContacts();
            printf("\nExiting System. Goodbye!\n");
            break;
        default:
            printf("\nInvalid choice. Please enter a valid key (1-6).\n");
        }
    } while (choice != 6);

    return 0;
}