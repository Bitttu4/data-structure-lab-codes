#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Configuration ---
#define TABLE_SIZE 50 // Defines the number of "buckets" in our hash table.

// --- Data Structure Definitions ---

// The core structure for a contact's information.
typedef struct Contact
{
    char name[100];
    char phone[20];
    char email[100];
} Contact;

// The node for our linked list. Each node holds a contact
// and a pointer to the next node in the chain.
typedef struct ContactNode
{
    Contact data;
    struct ContactNode *next;
} ContactNode;

// --- Global Hash Table ---
// This is our main data storage. It's an array of pointers to ContactNodes.
// We initialize all entries to NULL, indicating empty chains.
ContactNode *hashTable[TABLE_SIZE] = {NULL};

// --- Function Prototypes (Declarations) ---
unsigned int hash(const char *name);
void add_contact();
void search_contact();
void delete_contact();
void display_all_contacts();
void display_menu();
void clear_input_buffer();

// --- Main Function: The Program's Entry Point ---
int main()
{
    int choice = 0;

    while (1)
    {
        display_menu();

        // Check if scanf successfully read an integer.
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer(); // Clear the bad input
            continue;             // Skip the rest of the loop
        }
        clear_input_buffer(); // Clear the newline character after the number

        switch (choice)
        {
        case 1:
            add_contact();
            break;
        case 2:
            search_contact(); 
            break;
        case 3:
            delete_contact();
            break;
        case 4:
            display_all_contacts();
            break;
        case 5:
            printf("Exiting program. Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    }

    return 0;
}

// --- Function Definitions (Implementations) ---

/**
 * @brief Simple hash function to convert a name string into an index for the hash table.
 * @param name The contact's name to hash.
 * @return An unsigned integer representing the calculated table index.
 */
unsigned int hash(const char *name)
{
    unsigned int hash_value = 0;
    while (*name)
    {
        hash_value = (hash_value << 5) + *name++; // A simple and effective hashing algorithm
    }
    return hash_value % TABLE_SIZE;
}

/**
 * @brief Adds a new contact to the hash table.
 */
void add_contact()
{
    ContactNode *newNode = (ContactNode *)malloc(sizeof(ContactNode));
    if (newNode == NULL)
    {
        printf("Error: Memory allocation failed!\n");
        return;
    }

    printf("Enter Name: ");
    fgets(newNode->data.name, 100, stdin);
    newNode->data.name[strcspn(newNode->data.name, "\n")] = 0; // Remove trailing newline

    printf("Enter Phone Number: ");
    fgets(newNode->data.phone, 20, stdin);
    newNode->data.phone[strcspn(newNode->data.phone, "\n")] = 0;

    printf("Enter Email: ");
    fgets(newNode->data.email, 100, stdin);
    newNode->data.email[strcspn(newNode->data.email, "\n")] = 0;

    // Calculate the hash index and insert the new node at the head of the list.
    unsigned int index = hash(newNode->data.name);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf(" Contact added successfully!\n");
}

/**
 * @brief Searches for a contact by name and displays their details.
 */
void search_contact()
{
    char name_to_find[100];
    printf("Enter the name to search for: ");
    fgets(name_to_find, 100, stdin);
    name_to_find[strcspn(name_to_find, "\n")] = 0;

    unsigned int index = hash(name_to_find);
    ContactNode *current = hashTable[index];

    while (current != NULL)
    {
        if (strcmp(current->data.name, name_to_find) == 0)
        {
            printf("\n--- Contact Found ---\n");
            printf("Name:  %s\n", current->data.name);
            printf("Phone: %s\n", current->data.phone);
            printf("Email: %s\n", current->data.email);
            printf("---------------------\n");
            return;
        }
        current = current->next;
    }

    printf("Contact not found.\n");
}

/**
 * @brief Deletes a contact from the hash table by name.
 */
void delete_contact()
{
    char name_to_delete[100];
    printf("Enter the name of the contact to delete: ");
    fgets(name_to_delete, 100, stdin);
    name_to_delete[strcspn(name_to_delete, "\n")] = 0;

    unsigned int index = hash(name_to_delete);
    ContactNode *current = hashTable[index];
    ContactNode *prev = NULL;

    while (current != NULL)
    {
        if (strcmp(current->data.name, name_to_delete) == 0)
        {
            if (prev == NULL)
            { // The node to delete is the head of the list
                hashTable[index] = current->next;
            }
            else
            { // The node is in the middle or at the end
                prev->next = current->next;
            }
            free(current);
            printf("Contact deleted successfully.\n");
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("Contact not found. Nothing to delete.\n");
}

/**
 * @brief Iterates through the entire hash table and prints all stored contacts.
 */
void display_all_contacts()
{
    printf("\n--- All Contacts ---\n");
    int found = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        ContactNode *current = hashTable[i];
        while (current != NULL)
        {
            found = 1;
            printf("Name: %-20s | Phone: %-15s | Email: %s\n",
                   current->data.name, current->data.phone, current->data.email);
            current = current->next;
        }
    }
    if (!found)
    {
        printf("No contacts to display.\n");
    }
    printf("--------------------\n");
}

/**
 * @brief Displays the user menu.
 */
void display_menu()
{
    printf("\n--- Contact Management System ---\n");
    printf("1. Add a new contact\n");
    printf("2. Search for a contact\n");
    printf("3. Delete a contact\n");
    printf("4. Display all contacts\n");
    printf("5. Exit\n");
    printf("----------------------------------\n");
    printf("Enter your choice: ");
}

/**
 * @brief Clears the standard input buffer to prevent issues with scanf and fgets.
 */
void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}