#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "file.h"

#define FILE_NAME "contacts.csv"

/*
 * Reads data from the CSV file into the RAM array at startup.
 */
void loadContacts()
{
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL)
    {
        printf("No existing contacts found. Starting fresh.\n");
        contactCount = 0;
        return;
    }

    contactCount = 0;

    /* * fscanf parses the CSV file format.
     * %[^,] means "read everything until you hit a comma".
     * %[^\n] means "read everything until you hit a newline".
     */
    while (fscanf(file, "%[^,],%[^,],%[^\n]\n",
                  addressBook[contactCount].name,
                  addressBook[contactCount].phone,
                  addressBook[contactCount].email) == 3)
    {

        contactCount++;
        if (contactCount >= MAX_CONTACTS)
            break; // Prevent memory overflow
    }

    fclose(file);
    printf("Successfully loaded %d contacts from file.\n", contactCount);
}

/*
 * Writes the current RAM array back to the CSV file before exiting.
 */
void saveContacts()
{
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL)
    {
        printf("Error: Could not save contacts to file.\n");
        return;
    }

    /* Loop through active contacts and save as comma-separated values */
    for (int i = 0; i < contactCount; i++)
    {
        fprintf(file, "%s,%s,%s\n",
                addressBook[i].name,
                addressBook[i].phone,
                addressBook[i].email);
    }

    fclose(file);
    printf("Contacts successfully saved to %s.\n", FILE_NAME);
}