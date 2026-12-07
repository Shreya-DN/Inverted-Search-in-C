
#include "inverted.h"

// Display all words and their file occurrence details
void display_database(hash *HT)
{
    int i;

    printf("\n========== INVERTED SEARCH DATABASE ==========\n");

    // Traverse all 27 hash table indexes
    for(i = 0; i < 27; i++)
    {
        M_node *main_temp = HT[i].H_link;

        // Print the index only if it contains words
        if(main_temp != NULL)
        {
            printf("\nIndex : %d\n", HT[i].index);
        }

        // Traverse all main nodes at the current index
        while(main_temp != NULL)
        {
            printf("  Word : %s\n", main_temp->word);
            printf("  Total Files : %d\n", main_temp->file_count);

            // Start traversing the sub node list
            S_node *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                // Display filename and word occurrence count
                printf("      %s  ->  %d occurrence(s)\n",sub_temp->filename, sub_temp->word_count);

                sub_temp = sub_temp->sub_link;  // Move to the next sub node
            }

            printf("\n");
            main_temp = main_temp->main_link;  // Move to the next main node
        }
    }

    printf("==============================================\n");
}
