#include "library.h"

void display_books(void)
{
    FILE *fp = fopen(BOOK_FILE, "rb");
    BOOK book;
    int found = 0;

    printf("\n--- All Books ---\n");
    if (fp == NULL)
    {
        printf("No book records found.\n");
        return;
    }

    printf("%-8s %-30s %-25s %-10s\n", "ID", "TITLE", "AUTHOR", "QUANTITY");
    printf("--------------------------------------------------------------------------\n");

    while (fread(&book, sizeof(BOOK), 1, fp) == 1)
    {
        printf("%-8d %-30.30s %-25.25s %-10d\n",
               book.book_id, book.title, book.author, book.quantity);
        found = 1;
    }

    if (!found)
        printf("No books available.\n");

    fclose(fp);
}
