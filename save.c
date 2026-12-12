#include"inverted.h"

void save_data(hash_t arr[], char fileName[])
{
    if(strstr(fileName, ".txt") == NULL)
    {   
        printf(RED "FILE EXTENSION MISSING\n" RESET);
        return;
    }

    FILE *fp = fopen(fileName, "w");

    if(fp == NULL)
    {
        return;
    }

    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            mainNode_t *Mtemp = arr[i].link;

            while(Mtemp != NULL)
            {
                fprintf(fp, "#%d;%s;%d;",i, Mtemp -> word, Mtemp -> file_count);

                subNode_t *Stemp = Mtemp -> sublink;

                while(Stemp != NULL)
                {
                    fprintf(fp, "%s;%d;", Stemp -> file_name, Stemp -> word_count);
                    Stemp = Stemp -> link;
                }

                fprintf(fp, "#\n");

                Mtemp = Mtemp -> link;
            }
        }
    }

    printf(GREEN "FILE IS CREATED WITH THE RESPECTIVE CONTENT\n" RESET);

    fclose(fp);
    return;
}