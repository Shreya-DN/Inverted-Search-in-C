
#include "inverted.h"
#include <ctype.h>

// Initialize all hash table indexes
void hash_update(hash HT[])
{
    int i;

    for(i = 0; i < 27; i++)
    {
        HT[i].index = i;       // Assign the index number
        HT[i].H_link = NULL;   // Initialize the main node link
    }
}

// Validate command-line filenames and create a filename list
void validate_files(char *argv[], F_node **head)
{
    int i;

    // Create the first node using the first command-line filename
    if(*head == NULL)
    {
        *head = new_create(argv[1]);
    }

    i = 2;

    F_node *temp, *prev;

    // Traverse the remaining command-line filenames
    while(argv[i] != NULL)
    {
        temp = *head;
        prev = *head;

        // Check whether the filename is already present
        while(temp != NULL)
        {
            if(strcmp(argv[i], temp->f_name) == 0)
            {
                i++;
                printf("Duplicate File name\n");
                break;
            }

            prev = temp;          // Track the previous node
            temp = temp->link;    // Move to the next node
        }

        // If filename is not found, insert it at the end
        if(temp == NULL)
        {
            prev->link = new_create(argv[i]);
            i++;
        }
    }
}

// Create a new filename node
F_node *new_create(char file_name[])
{
    F_node *new = malloc(sizeof(F_node));

    if(new == NULL)
    {
        return NULL;
    }

    strcpy(new->f_name, file_name);
    new->link = NULL;

    return new;
}

// Find the hash table index for the given word
int get_index(char *word)
{
    // Alphabetic words are stored at indexes 0 to 25
    if(isalpha((unsigned char)word[0]))
    {
        return tolower((unsigned char)word[0]) - 'a';
    }
    else
    {
        return 26;  // Digits and special characters use index 26
    }
}

// Check whether a filename already exists in the list
int check_duplicates(F_node *head, char *f_name)
{
    while(head != NULL)
    {
        if(strcmp(head->f_name, f_name) == 0)
        {
            return 1;  // Filename already exists
        }

        head = head->link;  // Move to the next node
    }

    return 0;  // Filename not found
}

// Insert a new filename node at the end of the list
int insert_last(F_node **head, char *f_name)
{
    F_node *new = new_create(f_name);

    if(new == NULL)
    {
        return FAILURE;
    }

    // If the list is empty, make the new node the head
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    F_node *temp = *head;

    // Traverse to the last node
    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;  // Attach the new node at the end

    return SUCCESS;
}
