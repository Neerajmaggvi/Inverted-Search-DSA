#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include"color.h"

#define SUCCESS 0
#define FAILURE -1

//Structure for sub node
typedef struct sub_node
{
    int word_count;
    char file_name[30];
    struct sub_node *link;
}subNode_t;

// Structure for main node
typedef struct main_node
{
    int file_count;
    char word[30];
    subNode_t *sublink;
    struct main_node *link;
}mainNode_t;

// Structure for hash table
typedef struct hash
{
    int index;
    mainNode_t *link;
}hash_t;

// Structure for Single linked list
typedef struct file_node
{
    char file_name[30];
    struct file_node *link;
}fileNode_t;

typedef struct update_file_node
{
    char update_file_name[30];
    struct update_file_node *link;
}update_file_t;

// Function to print the menu
void print_menu(void);

// Function to check argc count
int validate_argc(int argc);

// Function to validate files 
int validate_files(char files[]);

// Function to add the file names into list.
int insert_last(fileNode_t **head, char actual_file[]);

// function for update function 
int insert_last_update(update_file_t **head, char update_file_name[]);

// Function to check if the duplicates.
int check_duplicates(fileNode_t *head, char *actual_file);

// Function to print the list
void print_list(fileNode_t *head);

//----------------create database functions-----------------
int initialize_hash_table(hash_t *arr, int size);
int insert_main_node(mainNode_t **head, char word[]);
int insert_sub_node(subNode_t **head, char fileName[]);
int get_hash_index(char ch);
mainNode_t *search_word(hash_t arr[], char str[]);
int create_database(fileNode_t **head, hash_t arr[], int size);
//-----------------------------------------------------------

//--------------------Display database-------------------------
void display_database(fileNode_t *head, hash_t arr[], int size);

//----------------------search word in database---------------
void serach_word_print(hash_t arr[], char str[]);

//----------------------save data into file-------------------
void save_data(hash_t arr[], char fileName[]);

//----------------------update database function---------------
int update_db(char data_base_file[], hash_t arr[], update_file_t **update_file_head);

//-----------------------delete node in list---------------------
void delete_node(fileNode_t **head, char gfile_name[]);

//-----------------------compare 2 list and remove dup-----------------
void compare_lists(update_file_t **head1, fileNode_t **head2);

//--------------------------remove duplicates from update list-------------
void remove_duplicates(update_file_t **head);

//-----------------temp------------------------------------
void print_update_list(update_file_t *head);