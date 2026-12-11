#include"inverted.h"

int validate_argc(int argc)
{
    if(argc < 2)
    {
        printf(RED "FEW ARGUMENTS RETRY\n" RESET);
        return FAILURE;
    }
    else
    {
        return SUCCESS;
    }
}

int validate_files(char files[])
{
    if(strstr(files, ".txt") != NULL)
    {
        FILE *fp = fopen(files, "r");

        if(fp == NULL)
        {
            printf(RED "FILE DOES NOT EXIST!\n" RESET);
            return FAILURE;
        }

        if(getc(fp) == EOF)
        {
            printf(RED "FILE IS EMPTY RETRY!\n" RESET);
            fclose(fp);
            return FAILURE;
        }
    }
    else
    {
        printf(RED "FILE EXTENSION SHOULD BE .txt" RESET);
        return FAILURE;
    }

    return SUCCESS;
}