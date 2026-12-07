
#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function return status
#define SUCCESS 1
#define FAILURE 0

// Linked list to store filenames
typedef struct file
{
    char f_name[20];
    struct file *link;
} F_node;

// Sub node stores filename and word occurrence count
typedef struct Sub
{
    int word_count;
    char filename[20];
    struct Sub *sub_link;
} S_node;

// Main node stores a unique word and its file details
typedef struct Main
{
    char word[25];
    int file_count;
    S_node *sub_link;
    struct Main *main_link;
} M_node;

// Hash table containing 27 indexes
typedef struct Hashtable
{
    int index;
    M_node *H_link;
} hash;

// Database operations
void create_database(hash *HT, F_node *head);
void display_database(hash *HT);
void search_database(hash *HT);
void save_database(hash *HT);
int update_database(hash *HT, F_node **head);

// Filename linked-list operations
void validate_files(char *argv[], F_node **head);
int insert_last(F_node **head, char *f_name);
int check_duplicates(F_node *head, char *f_name);
int print_filenames(F_node *head);
F_node *new_create(char file_name[]);

// Hash table operations
int get_index(char *word);
void hash_update(hash HT[]);
void insert_word(hash *HT, char *word, char *filename);
void free_database(hash *HT);
void free_file_list(F_node *head);
#endif
