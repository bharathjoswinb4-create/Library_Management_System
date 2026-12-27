#include "library.h"

static void display_menu(void)
{
   printf("\n");
printf("          +------------------------------------------+\n");
printf("          |                                          |\n");
printf("          |          LIBRARY MANAGEMENT SYSTEM       |\n");
printf("          |                                          |\n");
printf("          |  1.  Add New Book                        |\n");
printf("          |  2.  Update Book Details                 |\n");
printf("          |  3.  Remove Book                         |\n");
printf("          |  4.  Search Book                         |\n");
printf("          |  5.  View All Books                      |\n");
printf("          |  6.  Issue Book                          |\n");
printf("          |  7.  Return Book                         |\n");
printf("          |  8.  List Issued Books                   |\n");
printf("          |  9.  Save Data                           |\n");
printf("          |  10. Exit                                |\n");
printf("          |                                          |\n");
printf("          +------------------------------------------+\n");
printf("\n");
}

int main(void)
{
    int choice;

    while (1)
    {
        display_menu();
        choice = read_int("Enter your choice: ");

        switch (choice)
        {
            case 1: add_book(); break;
            case 2: update_book(); break;
            case 3: delete_book(); break;
            case 4: search_book(); break;
            case 5: display_books(); break;
            case 6: issue_book(); break;
            case 7: return_book(); break;
            case 8: display_issued_books(); break;
            case 9: save_data(); break;
            case 10:
                save_data();
                printf("Thank you for using Library Management System!\n");
                return 0;
            default:
                printf("Invalid choice. Please select 1 to 10.\n");
        }
    }
}
