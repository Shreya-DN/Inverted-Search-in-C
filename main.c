/*
name : shreya
Addmission ID: 26018_229
project name : Inverted search

project description:
File: inverted.c
1. hash_update()
Initializes all 27 hash table indexes. Each index is assigned its corresponding number, and the main-node pointer is initialized to NULL.

2. validate_files()
Validates the filenames passed through command-line arguments. It checks for duplicate filenames and creates a linked list containing only valid, non-duplicate filenames.

3. new_create()
Dynamically allocates memory for a new filename node, stores the filename, initializes its link to NULL, and returns the created node.

4. get_index()
Calculates the hash index based on the first character of a word. Alphabetic characters are mapped to indexes 0–25, while digits and special characters are mapped to index 26.

5. check_duplicates()
Checks whether a filename already exists in the filename linked list. It returns 1 if the file exists and 0 otherwise.

6. insert_last()
Creates a new filename node and inserts it at the end of the filename linked list.
File: create.c

7. create_database()
Reads the contents of each input file character by character, extracts words, calculates their hash indexes, and passes the extracted words along with their filenames to insert_word() for insertion into the database.

8. insert_word()
Inserts words into the hash table in sorted order. If the word already exists, it updates the occurrence count for the corresponding filename. If the word exists in a new file, it creates a new sub node and updates the file count. If the word is not present, it creates a new main node and its first sub node.
File: display.c

9. display_database()
Displays the complete inverted search database, including hash indexes, words, total number of files containing each word, filenames, and their respective occurrence counts.
File: search.c

10. search_database()
Accepts a word from the user, calculates its hash index, and searches for the word in the corresponding linked list. If the word is found, it displays the filenames containing the word and the number of occurrences in each file. Otherwise, it displays a word-not-found message.
File: save.c

11. save_database()
Saves the complete inverted search database into a backup file named backup.txt. It stores the hash index, word, file count, filenames, and occurrence counts in a structured format.
File: update.c

12. update_database()
Allows the user to add a new file to the existing database. It checks whether the filename already exists and verifies that the file can be opened. If valid, it adds the filename to the linked list and indexes the contents of the newly added file without disturbing the existing database.
File: free.c

13. free_database()
Traverses all 27 hash table indexes and releases the dynamically allocated memory occupied by the main nodes and their associated sub nodes.

14. free_file_list()
Traverses the filename linked list and releases the dynamically allocated memory occupied by each filename node.


$ gcc -Wall -Wextra -std=c11 *.c

$ ./a.out file1.txt file2.txt file3.txt

file1.txt-> file2.txt-> file3.txt->

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 1

Extracted word: Hi, Index: 7
Extracted word: helo, Index: 7
Extracted word: hi, Index: 7
Extracted word: hi, Index: 7
Extracted word: hi123, Index: 7
Extracted word: how, Index: 7
Extracted word: are, Index: 0
Extracted word: you, Index: 24
Extracted word: ?, Index: 26
Extracted word: hello, Index: 7
Extracted word: @, Index: 26
Extracted word: world, Index: 22

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 2

========== INVERTED SEARCH DATABASE ==========

Index : 0
  Word : are
  Total Files : 1
      file2.txt -> 1 occurrence(s)

Index : 7
  Word : Hi
  Total Files : 1
      file1.txt -> 1 occurrence(s)

  Word : hello
  Total Files : 1
      file3.txt -> 1 occurrence(s)

  Word : helo
  Total Files : 1
      file1.txt -> 1 occurrence(s)

  Word : hi
  Total Files : 1
      file1.txt -> 2 occurrence(s)

  Word : hi123
  Total Files : 1
      file2.txt -> 1 occurrence(s)

  Word : how
  Total Files : 1
      file2.txt -> 1 occurrence(s)

Index : 22
  Word : world
  Total Files : 1
      file3.txt -> 1 occurrence(s)

Index : 24
  Word : you
  Total Files : 1
      file2.txt -> 1 occurrence(s)

Index : 26
  Word : ?
  Total Files : 1
      file2.txt -> 1 occurrence(s)

  Word : @
  Total Files : 1
      file3.txt -> 1 occurrence(s)

==============================================

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 4

========== SEARCH DATABASE ==========
Enter word to search: hi

Word 'hi' found!
Hash Index  : 7
Total Files : 1

file1.txt -> 2 occurrence(s)

=====================================

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 3

Database saved successfully

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 5

Enter the file name to update database: file4.txt

Extracted word: hello, Index: 7
Extracted word: shreya, Index: 18
Extracted word: hello, Index: 7
Extracted word: 123, Index: 26
Extracted word: @, Index: 26

Database updated successfully

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 5

Enter the file name to update database: file4.txt

File already exists

Do you want to continue (y/n)? y

Select your choice among following operations:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit

Enter your choice : 6

Exiting...

*/


#include "inverted.h"

int main(int argc, char *argv[])
{
    // Check whether filenames are passed through command line
    if(argc < 2)
    {
        printf("Please pass filenames through command line\n");
        return FAILURE;
    }

    F_node *head = NULL;  // Head pointer for filename linked list
    hash HT[27];          // Create a hash table with 27 indexes

    hash_update(HT);                  // Initialize the hash table
    validate_files(argv, &head);      // Validate and store filenames

    F_node *temp = head;

    // Display the validated filenames
    while(temp != NULL)
    {
        printf("%s-> ", temp->f_name);
        temp = temp->link;
    }

    int option;
    int database_created = 0;  // Track whether database is already created
    char choice;

    do
    {
        // Display the main menu
        printf("\nSelect your choice among following operations:\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Save Database\n");
        printf("4. Search\n");
        printf("5. Update Database\n");
        printf("6. Exit\n\n");
        printf("Enter your choice : ");

        // Read the user's menu choice
        if(scanf("%d", &option) != 1)
        {
            printf("Invalid input\n");
            return FAILURE;
        }

        // Perform the selected database operation
        switch(option)
        {
            case 1:
                // Create the database only once
                if(database_created == 0)
                {
                    create_database(HT, head);
                    database_created = 1;
                }
                else
                {
                    printf("Database already created\n");
                }
                break;

            case 2:
                display_database(HT);  // Display all indexed words
                break;

            case 3:
                save_database(HT);    // Save database into backup file
                break;

            case 4:
                search_database(HT);  // Search for a word
                break;

            case 5:
                update_database(HT, &head);  // Add a new file to the database
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("INFO : Please enter the valid option\n");
                break;
        }

        // Ask whether the user wants to continue
        if(option != 6)
        {
            printf("\nDo you want to continue (y/n)? ");
            scanf(" %c", &choice);

            if(choice == 'n' || choice == 'N')
                break;
        }

    } while(option != 6);
    free_database(HT);
    free_file_list(head);
    return 0;
}
