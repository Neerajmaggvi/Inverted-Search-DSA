#include"inverted.h"

int update_db(char data_base_file[], hash_t arr[], update_file_t **update_file_head)
{
    FILE *fp = fopen(data_base_file, "r");

    if(fp == NULL)
    {
        return FAILURE;
    }

    char ch = fgetc(fp);

    if(ch != '#')
    {
        fclose(fp);
        printf(RED "FILE ENTERED IS NOT A DATABASE FILE!\n" RESET);
        return FAILURE;
    }

    fseek(fp, -3, SEEK_END);
    ch = fgetc(fp);

    if(ch != '#')
    {
        fclose(fp);
        printf(RED "FILE ENTERED IS NOT A DATABASE FILE!\n" RESET);
        return FAILURE;
    }

    rewind(fp);

    int index, file_count, word_count;
    char word[50], file_name[50];

    while (fscanf(fp, " #%d;%49[^;];%d;", &index, word, &file_count) == 3)
    {
        
        if(index >= 0 && index <= 26)
        {
            mainNode_t *main = malloc(sizeof(mainNode_t));

            if(main == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(main -> word, word);
            main -> file_count = file_count;
            main -> sublink = NULL;
            main -> link = NULL;

            if(arr[index].link == NULL)
            {
                arr[index].link = main;
            }
            else
            {
                mainNode_t *temp = arr[index].link;

                while(temp -> link != NULL)
                {
                    temp = temp -> link;
                }

                temp -> link = main;
            }

            for (int i = 0; i < file_count; i++)
            {
                if (fscanf(fp, "%49[^;];%d;", file_name, &word_count) != 2)
                {
                    fclose(fp);
                    return FAILURE;
                }

                //--------------------------------------------------------------
                update_file_t *new = malloc(sizeof(update_file_t));

                if(new == NULL)
                {
                    return FAILURE;
                }

                if(insert_last_update(update_file_head, file_name) == FAILURE)
                {
                    return FAILURE;
                }
                //--------------------------------------------------------------

                subNode_t *subnode = malloc(sizeof(subNode_t));

                if(subnode == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(subnode -> file_name, file_name);
                subnode -> word_count = word_count;
                subnode -> link = NULL;

                if (main->sublink == NULL)
                {
                    main -> sublink = subnode;
                }
                else
                {
                    subNode_t *Stemp = main -> sublink;

                    while(Stemp -> link != NULL)
                    {
                        Stemp = Stemp -> link;
                    }

                    Stemp -> link = subnode;
                }
            }

            fscanf(fp, " #");
        } 
        else
        {
            fclose(fp);
            return FAILURE;
        }
    }

    fclose(fp); 
    remove_duplicates(update_file_head);
    // print_update_list(*update_file_head);
    return SUCCESS;
}