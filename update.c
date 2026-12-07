
#include "inverted.h"

// Add a new file to the existing database
int update_database(hash *HT, F_node **head)
{
    char filename[20];

    printf("Enter the file name to update database: ");
    scanf("%19s", filename);

    // Check whether the filename is already present
    if(check_duplicates(*head, filename))
    {
        printf("File already exists\n");
        return FAILURE;
    }

    // Check whether the given file exists and can be opened
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("File does not exist\n");
        return FAILURE;
    }

    fclose(fp);  // Close the file after validation

    // Insert the new filename at the end of the filename list
    if(insert_last(head, filename) == FAILURE)
    {
        printf("Unable to insert filename\n");
        return FAILURE;
    }

    // Find the newly inserted filename node
    F_node *new_file = *head;

    while(new_file->link != NULL)
    {
        new_file = new_file->link;
    }

    // Create database entries using only the newly added file
    create_database(HT, new_file);

    printf("Database updated successfully\n");

    return SUCCESS;
}
