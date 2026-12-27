#include "library.h"
#include <string.h>
#include <ctype.h>

static int contains_ignore_case(const char *text, const char *key)
{
    size_t i, j;
    size_t text_len = strlen(text);
    size_t key_len = strlen(key);

    if (key_len == 0)
        return 1;

    for (i = 0; i + key_len <= text_len; i++)
    {
        for (j = 0; j < key_len; j++)
        {
            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)key[j]))
                break;
        }

        if (j == key_len)
            return 1;
    }

    return 0;
}

void search_book(void)
{
    FILE *fp;
    BOOK book;
    int choice, id, found = 0;
    char key[100];

    printf("\n--- Search Book ---\n");
    printf("1. By Book ID\n");
    printf("2. By Book Name\n");
    printf("3. By Author Name\n");

    choice = read_int("Enter choice: ");

    if (choice == 1)
        id = read_int("Enter Book ID: ");
    else if (choice == 2)
        read_string("Enter book name or part of name: ", key, sizeof(key));
    else if (choice == 3)
        read_string("Enter author name or part of name: ", key, sizeof(key));
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    fp = fopen(BOOK_FILE, "rb");
    if (fp == NULL)
    {
        printf("No book records found.\n");
        return;
    }

    while (fread(&book, sizeof(BOOK), 1, fp) == 1)
    {
        int match = 0;

        if (choice == 1)
            match = (book.book_id == id);
        else if (choice == 2)
            match = contains_ignore_case(book.title, key);
        else
            match = contains_ignore_case(book.author, key);

        if (match)
        {
           printf("\n");
printf("====================================\n");
printf("          BOOK DETAILS             \n");
printf("====================================\n");
printf("Book ID   : %d\n", book.book_id);
printf("Title     : %s\n", book.title);
printf("Author    : %s\n", book.author);
printf("Quantity  : %d\n", book.quantity);
printf("====================================\n");
            found = 1;
        }
    }

    if (!found)
        printf("No matching book found.\n");

    fclose(fp);
}
