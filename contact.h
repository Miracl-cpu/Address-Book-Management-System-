#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

/* * Structure representing a single contact.
 * We use fixed-size character arrays for simplicity and strict memory bounds.
 */
typedef struct
{
    char name[50];
    char phone[15];
    char email[50];
} Contact;

/* * Global variables shared across the entire program using the 'extern' keyword.
 * - addressBook: The RAM array that holds active contacts.
 * - contactCount: Tracks exactly how many slots in the array are currently full.
 */
extern Contact addressBook[MAX_CONTACTS];
extern int contactCount;

// Core functions
void createContact();
void listContacts();
void searchContact();
void editContact();
void deleteContact();

// Helper
void flush_stdin();

#endif