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

// Comapre 2 linked lists 
void compare_lists(update_file_t **head1, fileNode_t **head2)
{
    update_file_t *Utemp = *head1;
    fileNode_t *Atemp;

    while(Utemp != NULL)
    {
        Atemp = *head2;

        while(Atemp != NULL)
        {
            fileNode_t *next = Atemp -> link;

            if(strcmp(Atemp -> file_name, Utemp -> update_file_name) == 0)
            {
                delete_node(head2, Atemp -> file_name);
            }

            Atemp = next;
        }
        
        Utemp = Utemp -> link;
    }
}

// Delete the node
void delete_node(fileNode_t **head, char gfile_name[])
{
    if(*head == NULL)
    {
        return;
    }

    fileNode_t *temp = *head;
    fileNode_t *prev = NULL;

    if(strcmp((*head) -> file_name, gfile_name) == 0)
    {
        *head = temp -> link;
        free(temp);
        return;
    }

    while(strcmp(temp -> file_name, gfile_name) != 0 && temp != NULL)
    {
        prev = temp;
        temp = temp -> link;
    }

    prev -> link = temp -> link;
    free(temp);
    return;
}

// Insert function for update files
int insert_last_update(update_file_t **head, char update_file_name[])
{
    update_file_t *new = malloc(sizeof(update_file_t));

    if(new == NULL)
    {
        return FAILURE;
    }

    strcpy(new -> update_file_name, update_file_name);
    new -> link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    update_file_t *temp = *head;

    while(temp -> link != NULL)
    {
        temp = temp -> link;
    }

    temp -> link = new;
    return SUCCESS;
}

// support function to delete duplicates
void remove_duplicates(update_file_t **head)
{
    update_file_t *temp = *head;
    update_file_t *prev;
    update_file_t *current;

    while(temp != NULL)
    {
        prev = temp;
        current = temp -> link;

        while(current != NULL)
        {
            if(strcmp(temp -> update_file_name, current -> update_file_name) == 0)
            {
                prev -> link = current -> link;
                free(current);
                current = prev -> link;
            }
            else
            {
                prev = current;
                current = current -> link;
            }
        }

        temp = temp -> link;
    }
}

// support function
void print_update_list(update_file_t *head)
{
    if(head == NULL)
    {
        printf("Update list is empty.\n");
        return;
    }

    while(head != NULL)
    {
        printf("%s -> ", head -> update_file_name);
        head = head -> link;
    }

    printf("NULL\n");
}