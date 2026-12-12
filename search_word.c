#include"inverted.h"

void serach_word_print(hash_t arr[], char str[])
{
    mainNode_t *found = search_word(arr, str);

    if (found == NULL)
    {
        printf(RED "WORD NOT FOUND!\n" RESET);
        return;
    }

    printf(GREEN "WORD FOUND\n" RESET);
    printf("FILE COUNT: %d\n", found->file_count);
    printf("WORD STORED IN THE NODE: %s\n\n", found->word);

    for (subNode_t *s = found->sublink; s != NULL; s = s->link)
    {
        printf("\tWORD COUNT: %d\n", s->word_count);
        printf("\tFILE NAME: %s\n\n", s->file_name);
    }
}