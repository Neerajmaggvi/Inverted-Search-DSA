#include"inverted.h"

int main()
{
    print_menu();

    int option;

    printf("Enter you option here: ");
    scanf("%d", &option);

    switch(option)
    {
        case 1: 
        // Create database
        break;
        case 2:
        // Display database
        break;
        case 3:
        // Search database
        break;
        case 4:
        // Update database
        break;
        case 5:
        // Save database
        break;
        case 6:
        // Just to exit the switch
        break;
        default:
        printf(RED "INVALID INPUT TRY AGAIN\n" RESET);
    }

    return 0;
}