#include<stdio.h>
#include<string.h>
#include<stdlib.h>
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

// Function to print the menu
void print_menu(void);
