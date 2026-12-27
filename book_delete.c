#include "library.h"
#include <string.h>

void delete_book(void)
{
    FILE *source, *temp;
    BOOK book;
    int choice, id, found = 0;
    char key[TITLE_LEN];

    printf("\n--- Remove Book ---\n");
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

    source = fopen(BOOK_FILE, "rb");
    if (source == NULL)
    {
        printf("No book records found.\n");
        return;
    }

    temp = fopen("books_temp.dat", "wb");
    if (temp == NULL)
    {
        fclose(source);
        printf("Unable to create temporary file.\n");
        return;
    }

    while (fread(&book, sizeof(BOOK), 1, source) == 1)
    {
        int match = (choice == 1) ? (book.book_id == id)
                                  : (strcmp(book.title, key) == 0);

        if (match)
            found = 1;
        else
            fwrite(&book, sizeof(BOOK), 1, temp);
    }

    fclose(source);
    fclose(temp);

    if (!found)
    {
        remove("books_temp.dat");
        printf("Book not found.\n");
        return;
    }

    if (remove(BOOK_FILE) != 0 || rename("books_temp.dat", BOOK_FILE) != 0)
    {
        printf("Unable to replace book data file.\n");
        return;
    }

    printf("Book removed successfully.\n");
}
