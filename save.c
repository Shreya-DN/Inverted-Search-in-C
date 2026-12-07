
#include "inverted.h"

// Save the complete database into a backup file
void save_database(hash *HT)
{
    // Open backup file in write mode
    FILE *fp = fopen("backup.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to create backup file\n");
        return;
    }

    int i;

    // Traverse all 27 hash table indexes
    for(i = 0; i < 27; i++)
    {
        M_node *main_temp = HT[i].H_link;

        // Traverse all main nodes at the current index
        while(main_temp != NULL)
        {
            // Save index, word and total number of files
            fprintf(fp, "#%d;%s;%d;", HT[i].index,
                    main_temp->word, main_temp->file_count);

            // Start traversing the sub node list
            S_node *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                // Save filename and word occurrence count
                fprintf(fp, "%s;%d;", sub_temp->filename,
                        sub_temp->word_count);

                sub_temp = sub_temp->sub_link;  // Move to next sub node
            }

            fprintf(fp, "#\n");  // Mark the end of the current word record

            main_temp = main_temp->main_link;  // Move to next main node
        }
    }

    fclose(fp);  // Close the backup file
    printf("Database saved successfully\n");
}
