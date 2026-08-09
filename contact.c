#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

/* Clears leftover characters (like newline) from the input buffer */
void flush_stdin()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* ========================================================= */
/* VALIDATION HELPERS                      */
/* ========================================================= */

/* Validates that the name contains only alphabets and spaces */
int is_valid_name(const char *name)
{
    if (strlen(name) == 0)
        return 0;
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha(name[i]) && !isspace(name[i]))
            return 0;
    }
    return 1;
}

/* Validates exact 10-digit length, numbers only, and checks for uniqueness */
int is_valid_phone(const char *phone, int ignore_index)
{
    if (strlen(phone) != 10)
        return 0;
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(phone[i]))
            return 0;
    }

    // Uniqueness check
    for (int i = 0; i < contactCount; i++)
    {
        if (i == ignore_index)
            continue; // Skip the user's own index during an Edit
        if (strcmp(addressBook[i].phone, phone) == 0)
            return 0; // Match found
    }
    return 1;
}

/* Validates lowercase only, presence of '@', ends with '.com', and uniqueness */
int is_valid_email(const char *email, int ignore_index)
{
    int len = strlen(email);
    if (len < 5)
        return 0;

    for (int i = 0; i < len; i++)
    {
        if (isupper(email[i]))
            return 0;
    }

    char *at_sign = strchr(email, '@');
    if (!at_sign || strcmp(email + len - 4, ".com") != 0)
        return 0; // Must end in .com
    if (at_sign == email)
        return 0; // @ cannot be the very first character

    // Uniqueness check
    for (int i = 0; i < contactCount; i++)
    {
        if (i == ignore_index)
            continue;
        if (strcmp(addressBook[i].email, email) == 0)
            return 0;
    }
    return 1;
}

/* ========================================================= */
/* CORE OPERATIONS                       */
/* ========================================================= */

void createContact()
{
    if (contactCount >= MAX_CONTACTS)
    {
        printf("Error: Address Book is full!\n");
        return;
    }

    Contact newContact;
    int attempts;
    printf("\n--- Create New Contact ---\n");

    /* 3-Retry System for Name Validation */
    attempts = 0;
    while (attempts < 3)
    {
        printf("Enter Name (Alphabets & Spaces): ");
        fgets(newContact.name, sizeof(newContact.name), stdin);
        newContact.name[strcspn(newContact.name, "\n")] = 0;

        if (is_valid_name(newContact.name))
            break;
        attempts++;
        printf("Invalid name. Attempt %d of 3.\n", attempts);
    }
    if (attempts == 3)
    {
        printf("Operation cancelled.\n");
        return;
    }

    /* 3-Retry System for Phone Validation */
    attempts = 0;
    while (attempts < 3)
    {
        printf("Enter Phone (10 digits, unique): ");
        fgets(newContact.phone, sizeof(newContact.phone), stdin);
        newContact.phone[strcspn(newContact.phone, "\n")] = 0;

        if (is_valid_phone(newContact.phone, -1))
            break;
        attempts++;
        printf("Invalid/duplicate phone. Attempt %d of 3.\n", attempts);
    }
    if (attempts == 3)
    {
        printf("Operation cancelled.\n");
        return;
    }

    /* 3-Retry System for Email Validation */
    attempts = 0;
    while (attempts < 3)
    {
        printf("Enter Email (Lowercase, contains @.com, unique): ");
        fgets(newContact.email, sizeof(newContact.email), stdin);
        newContact.email[strcspn(newContact.email, "\n")] = 0;

        if (is_valid_email(newContact.email, -1))
            break;
        attempts++;
        printf("Invalid/duplicate email. Attempt %d of 3.\n", attempts);
    }
    if (attempts == 3)
    {
        printf("Operation cancelled.\n");
        return;
    }

    /* Assign valid contact to the array and increment count */
    addressBook[contactCount] = newContact;
    contactCount++;
    printf("\nSuccess! Contact saved.\n");
}

void listContacts()
{
    printf("\n=======================================================================\n");
    printf("%-5s | %-18s | %-12s | %-22s\n", "S.No", "Name", "Phone", "Email");
    printf("=======================================================================\n");
    if (contactCount == 0)
    {
        printf("Address book is empty.\n");
        return;
    }
    for (int i = 0; i < contactCount; i++)
    {
        /* Print with 1-based Serial Number (i + 1) for user readability */
        printf(" %-4d | %-18s | %-12s | %-22s\n",
               i + 1, addressBook[i].name, addressBook[i].phone, addressBook[i].email);
    }
    printf("=======================================================================\n");
}

/* * Helper function used by Search, Edit, and Delete.
 * Prints matches using a Temporary Serial Number (1, 2, 3...) to handle duplicate names cleanly.
 * Returns the true array index of the selected contact, or -1 if cancelled.
 */
int searchAndGetIndex()
{
    char term[50];
    int foundIndices[MAX_CONTACTS]; // Maps Temp IDs to Real Array Indices
    int matchCount = 0;

    printf("\nEnter Search Term (Name, Phone, or Email): ");
    fgets(term, sizeof(term), stdin);
    term[strcspn(term, "\n")] = 0;

    printf("\n--- Search Results ---\n");
    for (int i = 0; i < contactCount; i++)
    {
        if (strstr(addressBook[i].name, term) || strstr(addressBook[i].phone, term) ||
            strstr(addressBook[i].email, term))
        {

            foundIndices[matchCount] = i;
            matchCount++;
            printf("[%d] Name: %s | Phone: %s | Email: %s\n",
                   matchCount, addressBook[i].name, addressBook[i].phone, addressBook[i].email);
        }
    }

    if (matchCount == 0)
    {
        printf("No contacts found matching '%s'.\n", term);
        return -1;
    }

    if (matchCount == 1)
    {
        return foundIndices[0]; // Auto-select if there is only 1 match
    }

    int choice;
    printf("\nMultiple matches found. Enter the Serial Number (1-%d) to select, or 0 to cancel: ", matchCount);
    if (scanf("%d", &choice) == 1 && choice > 0 && choice <= matchCount)
    {
        flush_stdin();
        return foundIndices[choice - 1]; // Translate the user's choice back to the actual memory index
    }

    flush_stdin();
    return -1;
}

void searchContact()
{
    searchAndGetIndex();
    // Return value ignored since we only want to view the data
}

void editContact()
{
    printf("\n--- Edit Contact ---");
    int index = searchAndGetIndex();

    if (index == -1)
    {
        printf("Edit canceled.\n");
        return;
    }

    printf("\nEditing Contact: %s\n", addressBook[index].name);

    int editChoice;
    printf("1. Edit Name\n2. Edit Phone\n3. Edit Email\n4. Cancel\n");
    printf("Enter choice: ");
    if (scanf("%d", &editChoice) != 1)
    {
        flush_stdin();
        printf("Invalid choice.\n");
        return;
    }
    flush_stdin();

    int attempts = 0;

    /* Sub-menu logic: Apply the same 3-Retry system, but only to the selected field */
    switch (editChoice)
    {
    case 1:
        while (attempts < 3)
        {
            printf("Enter New Name: ");
            fgets(addressBook[index].name, 50, stdin);
            addressBook[index].name[strcspn(addressBook[index].name, "\n")] = 0;
            if (is_valid_name(addressBook[index].name))
                break;
            attempts++;
            printf("Invalid name. Attempt %d of 3.\n", attempts);
        }
        break;

    case 2:
        while (attempts < 3)
        {
            printf("Enter New Phone (10 digits): ");
            fgets(addressBook[index].phone, 15, stdin);
            addressBook[index].phone[strcspn(addressBook[index].phone, "\n")] = 0;

            // We pass 'index' so the validation doesn't throw a duplicate error against itself
            if (is_valid_phone(addressBook[index].phone, index))
                break;
            attempts++;
            printf("Invalid phone. Attempt %d of 3.\n", attempts);
        }
        break;

    case 3:
        while (attempts < 3)
        {
            printf("Enter New Email: ");
            fgets(addressBook[index].email, 50, stdin);
            addressBook[index].email[strcspn(addressBook[index].email, "\n")] = 0;
            if (is_valid_email(addressBook[index].email, index))
                break;
            attempts++;
            printf("Invalid email. Attempt %d of 3.\n", attempts);
        }
        break;

    case 4:
        printf("Edit canceled.\n");
        return;

    default:
        printf("Invalid choice.\n");
        return;
    }

    if (attempts == 3)
    {
        printf("Failed to update contact due to invalid input.\n");
    }
    else
    {
        printf("Contact Updated Successfully!\n");
    }
}

void deleteContact()
{
    printf("\n--- Delete Contact ---");
    int index = searchAndGetIndex();

    if (index == -1)
    {
        printf("Delete canceled.\n");
        return;
    }

    /* * Array Shifting Logic:
     * To delete an element in an array, we must shift every subsequent element
     * one position to the left to overwrite the target and close the gap.
     */
    for (int i = index; i < contactCount - 1; i++)
    {
        addressBook[i] = addressBook[i + 1];
    }

    // Decrement the total tracker so the leftover duplicate at the end is ignored
    contactCount--;
    printf("Contact deleted successfully!\n");
}