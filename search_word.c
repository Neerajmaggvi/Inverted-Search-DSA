#include"inverted.h"

int search_word(hash_t *arr, char *str)
{
    char ch = *str;
    int index = ch - 'a';

    if(arr[index].link == NULL)
    {
        return FAILURE;
    }

    mainNode_t *head = arr[index].link;
}