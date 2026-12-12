#include"inverted.h"

//------------------------Functions used in create database----------------------------------
// Initilize hash table
int initialize_hash_table(hash_t *arr, int size)
{
    for(int i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}

// Insert at last for main node
int insert_main_node(mainNode_t **head, char word[])
{
    mainNode_t *main = malloc(sizeof(mainNode_t));
    if(main == NULL)
    {
        return FAILURE;
    }

    main -> file_count = 1;
    strcpy(main -> word, word);
    main -> sublink = NULL;
    main -> link = NULL;
    if(*head == NULL)
    {
        *head = main;
        return SUCCESS;
    }

    mainNode_t *temp = *head;
    while(temp -> link != NULL)
    {
        temp = temp -> link;
    }

    temp -> link = main;
    return SUCCESS;
}

// Insert at last for sub node
int insert_sub_node(subNode_t **head, char fileName[])
{
    subNode_t *sub = malloc(sizeof(subNode_t));

    if(sub == NULL)
    {
        return FAILURE;
    }

    sub -> word_count = 1;
    strcpy(sub -> file_name, fileName);
    sub -> link = NULL;

    if(*head == NULL)
    {
        *head = sub;
        return SUCCESS;
    }

    subNode_t *temp = *head;
    while(temp -> link != NULL)
    {
        temp = temp -> link;
    }

    temp -> link = sub;
    return SUCCESS;
}

// Get the hash index
int get_hash_index(char ch)
{
    int index = ch - 'a';

    return index;
}
//------------------------------------------------------------------------------------------