content = """# Address Book Management System

## Overview
This is a robust, modular Address Book Management System written in C. It allows users to create, search, edit, delete, and list contacts. The system strictly follows a 5-file architecture, features persistent storage (saving to a CSV file), and enforces strict input validation loops to ensure data integrity.

## Features
* **Create Contact:** Add new contacts with automated strict validation (Alphabets only for names, 10-digit unique phone numbers, unique emails containing `@` and ending in `.com`).
* **List Contacts:** Display all saved contacts in a neatly formatted table.
* **Search Contact:** Search for a contact by Name, Phone, or Email. Handles duplicate names gracefully using Temporary Display IDs.
* **Edit Contact:** Modify an existing contact's details via a sub-menu. Safely validates new data without triggering duplicate errors on the user's own existing data.
* **Delete Contact:** Remove a contact from the system using an efficient array-shifting algorithm.
* **Persistent Storage:** Automatically loads existing contacts from `contacts.csv` on startup and saves all changes when cleanly exiting the program.
* **Robust Error Handling:** Features a strict 3-retry limit for invalid inputs to prevent infinite loops or system lockups.

## File Structure
The project uses a strict 5-file modular architecture to separate core logic from persistent storage:
* `main.c`: The entry point. Handles the main interactive menu and coordinates the application lifecycle (Load -> Menu Loop -> Save & Exit).
* `contact.c`: The core logic module. Contains all strict input validation algorithms and the array manipulation logic for creating, searching, editing, and deleting contacts.
* `contact.h`: The shared header file defining the `Contact` structure, global array limits, and core function prototypes.
* `file.c`: The persistent storage module. Handles reading from (`fscanf`) and writing to (`fprintf`) the CSV file.
* `file.h`: The header file declaring the load and save file operations.
* `contacts.csv`: The comma-separated database file where contact records are permanently stored (Auto-generated upon first save).

## How to Compile and Run
### Prerequisites
You will need a standard C compiler (like GCC) installed on your system.

### Compilation
Open your terminal or command prompt, navigate to the folder containing the project files, and run the following command to compile all C modules together:

gcc main.c contact.c file.c -o addressbook

On Linux / macOS:
./addressbook

DOS
addressbook.exe