
#include "inverted.h"

// Search for a word in the database
void search_database(hash *HT)
{
    char word[25];

    printf("\n========== SEARCH DATABASE ==========\n");
    printf("Enter word to search: ");
    scanf("%24s", word);

    // Find the hash index for the entered word
    int index = get_index(word);

    // Start searching from the selected hash index
    M_node *main_temp = HT[index].H_link;

    // Traverse the main node list to find the word
    while(main_temp != NULL)
    {
        if(strcmp(main_temp->word, word) == 0)
        {
            break;  // Word found
        }

        main_temp = main_temp->main_link;  // Move to next main node
    }

    // Check whether the word was found
    if(main_temp == NULL)
    {
        printf("\nWord '%s' not found in database.\n", word);
        printf("=====================================\n");
        return;
    }

    // Display the word details
    printf("\nWord '%s' found!\n", main_temp->word);
    printf("Hash Index  : %d\n", index);
    printf("Total Files : %d\n\n", main_temp->file_count);

    // Traverse the sub node list to display filenames and occurrence counts
    S_node *sub_temp = main_temp->sub_link;

    while(sub_temp != NULL)
    {
        printf("%s  ->  %d occurrence(s)\n",
               sub_temp->filename, sub_temp->word_count);

        sub_temp = sub_temp->sub_link;  // Move to next sub node
    }

    printf("\n=====================================\n");
}
