#include "library.h"
#include <string.h>

void add_book(void)
{
    BOOK book;

    printf("\n--- Add New Book ---\n");

    book.book_id = read_int("Enter Book ID: ");

    if (book.book_id <= 0)
    {
        printf("Book ID must be positive.\n");
        return;
    }

    if (book_exists(book.book_id, NULL))
    {
        printf("A book with this ID already exists.\n");
        return;
    }

    read_string("Enter Book Title: ", book.title, sizeof(book.title));
    read_string("Enter Author Name: ", book.author, sizeof(book.author));
    book.quantity = read_int("Enter Quantity: ");

    if (book.title[0] == '\0' || book.author[0] == '\0' || book.quantity < 0)
    {
        printf("Invalid book details. Title/author cannot be empty and quantity cannot be negative.\n");
        return;
    }

    if (write_book_record(&book))
        printf("Book added successfully.\n");
    else
        printf("Unable to save book record.\n");
}
