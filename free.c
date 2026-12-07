
#include "inverted.h"

void free_database(hash *HT)
{
    int i;

    // Traverse all 27 hash table indexes
    for(i = 0; i < 27; i++)
    {
        M_node *main_temp = HT[i].H_link;

        // Traverse the main node list
        while(main_temp != NULL)
        {
            M_node *main_next = main_temp->main_link;
            S_node *sub_temp = main_temp->sub_link;

            // Free all sub nodes connected to the main node
            while(sub_temp != NULL)
            {
                S_node *sub_next = sub_temp->sub_link;
                free(sub_temp);
                sub_temp = sub_next;
            }

            // Free the main node after freeing its sub nodes
            free(main_temp);
            main_temp = main_next;
        }

        // Reset the hash table link
        HT[i].H_link = NULL;
    }
}

void free_file_list(F_node *head)
{
    // Traverse the filename linked list
    while(head != NULL)
    {
        F_node *temp = head;
        head = head->link;

        // Free the current filename node
        free(temp);
    }
}
