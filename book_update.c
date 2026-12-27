#include "library.h"
#include <string.h>

void update_book(void)
{
    FILE *fp;
    BOOK book;
    int choice, id, found = 0;
    char key[TITLE_LEN];

    printf("\n--- Update Book Details ---\n");
    printf("1. By Book ID\n");
    printf("2. By Book Name (exact match)\n");

    choice = read_int("Enter choice: ");

    if (choice == 1)
        id = read_int("Enter Book ID: ");
    else if (choice == 2)
        read_string("Enter exact Book Title: ", key, sizeof(key));
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    fp = fopen(BOOK_FILE, "rb+");
    if (fp == NULL)
    {
        printf("No book records found.\n");
        return;
    }

    while (1)
    {
        long position = ftell(fp);

        if (fread(&book, sizeof(BOOK), 1, fp) != 1)
            break;

        if ((choice == 1 && book.book_id == id) ||
            (choice == 2 && strcmp(book.title, key) == 0))
        {
            printf("Current title: %s\n", book.title);
            printf("Current author: %s\n", book.author);
            printf("Current quantity: %d\n", book.quantity);

            read_string("Enter new title: ", book.title, sizeof(book.title));
            read_string("Enter new author: ", book.author, sizeof(book.author));
            book.quantity = read_int("Enter new quantity: ");

            if (book.title[0] == '\0' || book.author[0] == '\0' || book.quantity < 0)
            {
                printf("Invalid details. Update cancelled.\n");
                fclose(fp);
                return;
            }

            if (fseek(fp, position, SEEK_SET) == 0 &&
                fwrite(&book, sizeof(BOOK), 1, fp) == 1)
                printf("Book details updated successfully.\n");
            else
                printf("Unable to update book.\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found.\n");

    fclose(fp);
}
