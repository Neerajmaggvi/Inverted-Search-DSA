#include"inverted.h"

void display_database(fileNode_t *head, hash_t arr[], int size)
{
    printf("\n=============================================\n");
    printf("\t DATABASE INFORMATION \n");
    printf("================================================\n");

    if(head == NULL)
    {
        printf(GREEN "DATABASE IS EMPTY!\n" RESET);
    }
    for(int i = 0; i < size; i++)
    {
        if(arr[i].link != NULL)
        {
            printf("[%d] -> INDEX\n", i);
            printf("-----------------------------------\n");
            mainNode_t *Mtemp = arr[i].link;

            while(Mtemp != NULL)
            {
                printf("FILE COUNT: %d\n", Mtemp -> file_count);
                printf("WORD STORED IN THE NODE: %s\n", Mtemp -> word);
                printf("\n");

                subNode_t *Stemp = Mtemp -> sublink;

                while(Stemp != NULL)
                {
                    printf("\tWORD COUNT: %d\n", Stemp -> word_count);
                    printf("\tFILE NAME: %s\n", Stemp -> file_name);
                    printf("\n\n");

                    Stemp = Stemp -> link;
                }

                Mtemp = Mtemp -> link;
            }
        }
    }
}