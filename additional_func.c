#include"inverted.h"

// Prints the menu
void print_menu(void)
{
    printf(BLUE "\n--------------------------------\n" RESET);
    printf(BLUE "FUNCTIONALITIES INCLUDED: \n" RESET);
    printf(BLUE "----------------------------------\n" RESET);
    printf("[1]. CREATE DATABASE\n");
    printf("[2]. DISPLAY \n");
    printf("[3]. SEARCH \n");
    printf("[4]. UPDATE \n");
    printf("[5]. SAVE \n");
    printf("[6]. EXIT \n");
}

 // Insert last function to insert files in single linked list
int insert_last(fileNode_t **head, char actual_file[])
{
    fileNode_t *new = malloc(sizeof(fileNode_t));

    if(new == NULL)
    {
        return FAILURE;
    }

    strcpy(new -> file_name, actual_file);
    new -> link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    fileNode_t *temp = *head;

    while(temp -> link != NULL)
    {
        temp = temp -> link;
    }

    temp -> link = new;
    return SUCCESS;
}

// Check dupliactes are present in the list or not
int check_duplicates(fileNode_t *head, char actual_file[]) 
{
    while(head != NULL)
    {
        if(strcmp(head -> file_name, actual_file) != 0)
        {
            head = head -> link;
        }
        else
        {
            return FAILURE;
        }
    }

    if(head == NULL)
    {
        return SUCCESS;
    }
}

// Print list
void print_list(fileNode_t *head)
{
    while(head != NULL)
    {
        printf("%s ", head -> file_name);
        head = head -> link;
    }
}

