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

// To search the word
mainNode_t *search_word(hash_t arr[], char str[])
{
    char ch = tolower((unsigned char)*str);
    int index = ch - 'a';

    if(arr[index].link == NULL)
    {
        return NULL;
    }

    mainNode_t *Mtemp = arr[index].link;

    while(Mtemp != NULL)
    {
        if(strcmp(str, Mtemp -> word) == 0)
        {
            return Mtemp;
        }   

        Mtemp = Mtemp -> link;
    }

    return NULL;
}
//------------------------------------------------------------------------------------------

//--------------------------------Create database function----------------------------------
int create_database(fileNode_t **head, hash_t arr[], int size)
{
    fileNode_t *Ftemp = *head;

    while(Ftemp != NULL)
    {
        FILE *fp = fopen(Ftemp -> file_name, "r");

        if(fp == NULL)
        {
            return FAILURE;
        }

        char word[30];
        while(fscanf(fp, "%s", word) == 1)
        {
            char ch = tolower((unsigned char)*word);
            int index = get_hash_index(ch); 

            if(arr[index].link == NULL)
            {
                if(insert_main_node(&arr[index].link, word)== FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
                if(insert_sub_node(&arr[index].link -> sublink, Ftemp -> file_name) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
                continue;
            }

            mainNode_t *found = search_word(arr, word);

            if(found)
            {
                // word present 
                subNode_t *stemp = found -> sublink;

                while(stemp != NULL)
                {
                    if(strcmp(Ftemp -> file_name, stemp -> file_name) == 0)
                    {
                        (stemp -> word_count)++;
                        break;
                    }

                    stemp = stemp -> link;
                }

                if(stemp == NULL)
                {
                    if(insert_sub_node(&found->sublink, Ftemp -> file_name) == FAILURE)
                    {
                        fclose(fp);
                        return FAILURE;
                    }
                    (found->file_count)++;
                }
            }
            else
            {
                // word not present
                if(insert_main_node(&arr[index].link, word) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }

                mainNode_t *temp = arr[index].link;

                while(temp->link != NULL)
                {
                    temp = temp->link;
                }

                if(insert_sub_node(&temp->sublink, Ftemp->file_name) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
        }

        fclose(fp);
        Ftemp = Ftemp -> link;
    }    

    return SUCCESS;
}
//------------------------------------------------------------------------------------------