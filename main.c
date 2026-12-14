#include"inverted.h"

int main(int argc, char *argv[])
{
    printf("\n------------------------------------------\n");
    printf(BLUE "ERROR LIST\n" RESET);
    printf("-------------------------------------------\n");
    int argc_count = validate_argc(argc);

    if(argc_count == FAILURE)
    {
        return FAILURE;
    }

    fileNode_t *file_head = NULL;
    update_file_t *update_file_head = NULL;

    for(int i = 1; i < argc; i++)
    {
        int result = validate_files(argv[i]);
        int invalid = 0;

        if(result == FAILURE)
        {
            printf(RED "THEREFORE, FILE NUMBER %d -> (%s) IS INVALID\n" RESET, i, argv[i]);
            invalid = 1;
        }

        if(invalid)
        {
            continue;
        }

        int duplicate = check_duplicates(file_head, argv[i]);

        if(duplicate == FAILURE)
        {
            printf(RED "FILE NUMBER %d -> (%s) IS DUPLICATE\n" RESET, i, argv[i]);
        }
        else
        {
            int insert = insert_last(&file_head, argv[i]);

            if(insert == FAILURE)
            {
                printf(RED "INSERT LAST OPERATION FAILED\n" RESET);
            }
        }
    }

    int option;

    int size = 27;
    hash_t arr[size];

    initialize_hash_table(arr, 27);

    char data_base_file[30];
    int update = 0;
    int create = 0;

    while(1)
    {
        print_menu(); // Function that prints the menu.

        printf("Enter you option here: ");
        scanf("%d", &option);
        char str[30];
        char save_db[30];

        switch(option)
        {
            case 1://-------------------------------1------------------------------
            if(create == 0)
            {
                if(update == 1)
                {
                    compare_lists(&update_file_head, &file_head);
                }

                if(create_database(&file_head, arr, size) == FAILURE)
                {
                    printf(RED "ERROR PLEASE TRY AGAIN!\n" RESET);
                    return FAILURE;
                }

                printf(GREEN "DATABASE CREATED SUCCESSFULLY!\n" RESET);
                create = 1;
            }
            else
            {
                printf(RED "CREATE OPTION DISABLED\n" RESET);
            }
            break;
            case 2: //------------------------2---------------------------
            // Display database
            display_database(file_head, arr, size);
            break;
            case 3://-------------------------3--------------------------
            // Search database
            printf("ENTER A WORD YOU WANNA SEARCH IN DATABASE: ");
            scanf("%s", str);
            serach_word_print(arr, str);
            break;
            case 4://-----------------------4------------------------------
            // Update database
            if(update == 0 && create == 0)
            {
                printf("ENTER THE DATABASE FILE NAME: ");
                scanf("%s", data_base_file);
                if(update_db(data_base_file, arr, &update_file_head) == FAILURE)
                {
                    return FAILURE;
                }
                update = 1;
            }
            else
            {
                    printf(RED "UPDATE OPTION DISABLED..ERROR PLEASE TRY AGAIN!\n" RESET);
            }
            break;
            case 5://------------------------5---------------------------
            // Save database
            printf("ENTER THE FILE NAME TO STORE DATABASE CONTENT: ");
            scanf("%s", save_db);
            save_data(arr, save_db);
            break;
            case 6:
            // Just to exit the switch
            return 0;
            break;
            default:
            printf(RED "INVALID INPUT\n" RESET);
            return 0;
        }
    }

}