
#include "inverted.h"
#include <ctype.h>

// Insert the extracted word into the hash table

void insert_word(hash *HT, char *word, char *filename)
{
    int index = get_index(word);

    M_node *main_temp = HT[index].H_link;
    M_node *prev = NULL;

    // Traverse until the correct alphabetical position is found
    while(main_temp != NULL && strcmp(main_temp->word, word) < 0)
    {
        prev = main_temp;
        main_temp = main_temp->main_link;
    }

    // Check whether the word already exists
    if(main_temp != NULL && strcmp(main_temp->word, word) == 0)
    {
        // Search for the filename in the sub node list
        S_node *sub_temp = main_temp->sub_link;

        while(sub_temp != NULL)
        {
            if(strcmp(sub_temp->filename, filename) == 0)
            {
                sub_temp->word_count++;
                return;
            }

            sub_temp = sub_temp->sub_link;
        }

        // Word exists, but filename is new; create a sub node
        S_node *sub_new = malloc(sizeof(S_node));

        if(sub_new == NULL)
            return;

        sub_new->word_count = 1;
        strcpy(sub_new->filename, filename);
        sub_new->sub_link = NULL;

        // Find the last sub node
        S_node *last = main_temp->sub_link;

        while(last->sub_link != NULL)
            last = last->sub_link;

        last->sub_link = sub_new;
        main_temp->file_count++;
    }
    else
    {
        // Create a new main node
        M_node *new = malloc(sizeof(M_node));

        if(new == NULL)
            return;

        strcpy(new->word, word);
        new->file_count = 1;

        // Create the first sub node
        S_node *sub_new = malloc(sizeof(S_node));

        if(sub_new == NULL)
        {
            free(new);
            return;
        }

        sub_new->word_count = 1;
        strcpy(sub_new->filename, filename);
        sub_new->sub_link = NULL;

        new->sub_link = sub_new;

        // Insert the new node at the correct alphabetical position
        new->main_link = main_temp;

        if(prev == NULL)
            HT[index].H_link = new;
        else
            prev->main_link = new;
    }
}


// Read files and create the inverted search database
void create_database(hash *HT, F_node *head)
{
    F_node *file_temp = head;  // Start from the first filename node
    FILE *fp;

    // Traverse all filenames in the linked list
    while(file_temp != NULL)
    {
        fp = fopen(file_temp->f_name, "r");  // Open the current file

        if(fp == NULL)
        {
            printf("Unable to open %s\n", file_temp->f_name);
            file_temp = file_temp->link;
            continue;
        }

        int ch;
        char word[25];
        int i = 0;

        // Read the file one character at a time
        while((ch = fgetc(fp)) != EOF)
        {
            // Collect alphabets and digits into the word
            if(isalnum((unsigned char)ch))
            {
                if(i < 24)
                    word[i++] = ch;
            }
            else
            {
                // Process the collected word when a delimiter is found
                if(i > 0)
                {
                    word[i] = '\0';  // Terminate the word

                    printf("Extracted word: %s, Index: %d\n", word, get_index(word));

                    insert_word(HT, word, file_temp->f_name);
                    i = 0;  // Reset the word position
                }

                // Treat each special character as a separate token
                if(!isspace((unsigned char)ch))
                {
                    char special[2];

                    special[0] = ch;
                    special[1] = '\0';

                    printf("Extracted word: %s, Index: 26\n", special);

                    insert_word(HT, special, file_temp->f_name);
                }
            }
        }

        // Process the last word if the file ends without a delimiter
        if(i > 0)
        {
            word[i] = '\0';

            printf("Extracted word: %s, Index: %d\n",word, get_index(word));

            insert_word(HT, word, file_temp->f_name);
        }

        fclose(fp);                    // Close the current file
        file_temp = file_temp->link;   // Move to the next filename
    }
}
